#include "Client.h"

#include <QDBusMessage>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QUuid>

#ifndef BEE_VERSION
#define BEE_VERSION "0.0.0-unknown"
#endif

namespace
{
constexpr auto clockService = "org.bee.Clock";
constexpr auto clockPath = "/org/bee/Clock";
constexpr auto clockInterface = "org.bee.Clock";
} // namespace

Client::Client(QDBusConnection connection, QString statusFile, QObject* parent)
    : QObject(parent),
      connection_(std::move(connection)),
      statusFile_(std::move(statusFile)),
      watcher_(QString::fromLatin1(clockService),
               connection_,
               QDBusServiceWatcher::WatchForRegistration | QDBusServiceWatcher::WatchForUnregistration,
               this)
{
    // Subscribe to owner changes and signals before calling GetState (plan section 5.3).
    connect(&watcher_, &QDBusServiceWatcher::serviceRegistered, this, &Client::onServiceRegistered);
    connect(&watcher_, &QDBusServiceWatcher::serviceUnregistered, this, &Client::onServiceUnregistered);

    connection_.connect(QString::fromLatin1(clockService),
                        QString::fromLatin1(clockPath),
                        QString::fromLatin1(clockInterface),
                        QStringLiteral("StateChanged"),
                        this,
                        SLOT(onStateChanged(quint32)));

    connection_.connect(QString::fromLatin1(clockService),
                        QString::fromLatin1(clockPath),
                        QString::fromLatin1(clockInterface),
                        QStringLiteral("TimeChanged"),
                        this,
                        SLOT(onTimeChanged(qulonglong, qulonglong, QString)));

    fetchState();
}

bool Client::dispatchJson(const QJsonObject& cmd)
{
    QJsonObject enriched = cmd;
    enriched.insert(QStringLiteral("correlation_id"), QUuid::createUuid().toString(QUuid::WithoutBraces));
    const QString payload = QString::fromUtf8(QJsonDocument(enriched).toJson(QJsonDocument::Compact));
    QDBusMessage call = QDBusMessage::createMethodCall(
        QString::fromLatin1(clockService),
        QString::fromLatin1(clockPath),
        QString::fromLatin1(clockInterface),
        QStringLiteral("Dispatch"));
    call << payload;
    const QDBusMessage reply = connection_.call(call, QDBus::Block, 1500);
    if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty()) {
        return false;
    }
    const auto doc = QJsonDocument::fromJson(reply.arguments().first().toString().toUtf8());
    return doc.isObject() && doc.object().value(QStringLiteral("ok")).toBool(false);
}

bool Client::setVolume(int percent)
{
    if (percent < 0 || percent > 100)
        return false;
    return dispatchJson({
        {QStringLiteral("type"), QStringLiteral("set_volume")},
        {QStringLiteral("volume"), percent},
    });
}

bool Client::setBrightness(int percent)
{
    if (percent < 0 || percent > 100)
        return false;
    return dispatchJson({
        {QStringLiteral("type"), QStringLiteral("set_brightness")},
        {QStringLiteral("brightness"), percent},
    });
}

bool Client::nextApp()
{
    return dispatchJson({{QStringLiteral("type"), QStringLiteral("next_app")}});
}

bool Client::prevApp()
{
    return dispatchJson({{QStringLiteral("type"), QStringLiteral("prev_app")}});
}

bool Client::dismissToast()
{
    if (toastId_ <= 0)
        return false;
    return dispatchJson({
        {QStringLiteral("type"), QStringLiteral("dismiss_notification")},
        {QStringLiteral("id"), toastId_},
    });
}

bool Client::setThemeColor(const QString& key, const QString& hexColor)
{
    return dispatchJson({
        {QStringLiteral("type"), QStringLiteral("set_theme")},
        {key, hexColor},
    });
}

bool Client::updateActiveAppColor(const QString& key, const QString& hexColor)
{
    if (activeApp_.isEmpty())
        return false;
    return dispatchJson({
        {QStringLiteral("type"), QStringLiteral("update_app")},
        {QStringLiteral("id"), activeApp_},
        {key, hexColor},
    });
}

bool Client::startSetup()
{
    return dispatchJson({{QStringLiteral("type"), QStringLiteral("start_setup")}});
}

bool Client::completeSetup()
{
    return dispatchJson({{QStringLiteral("type"), QStringLiteral("complete_setup")}});
}

bool Client::refreshDiagnostics()
{
    return dispatchJson({{QStringLiteral("type"), QStringLiteral("refresh_diagnostics")}});
}

bool Client::refreshSensors()
{
    return dispatchJson({{QStringLiteral("type"), QStringLiteral("refresh_sensors")}});
}

void Client::onServiceRegistered(const QString&)
{
    revision_ = 0;
    fetchState();
}

void Client::onServiceUnregistered(const QString&)
{
    connected_ = false;
    revision_ = 0;
    audioStatus_ = QStringLiteral("unavailable");
    volumeActual_ = -1;
    backlightStatus_ = QStringLiteral("unavailable");
    brightnessActual_ = -1;
    writeStatusFile();
    emit stateUpdated();
}

void Client::onStateChanged(quint32 revision)
{
    if (!connected_ || revision > revision_) {
        fetchState();
    }
}

void Client::onTimeChanged(qulonglong, qulonglong, const QString& display)
{
    displayTime_ = display;
    const QStringList parts = display.split(QLatin1Char(':'));
    if (parts.size() == 3) {
        localHour_ = parts[0].toInt();
        localMinute_ = parts[1].toInt();
        localSecond_ = parts[2].toInt();
    }
    tickPhase_ = !tickPhase_;
    emit ticked(tickPhase_);
    if (activeKind_ == QStringLiteral("countdown") || activeKind_ == QStringLiteral("time-elapsed")) {
        fetchState();
        return;
    }
    writeStatusFile();
    emit stateUpdated();
}

void Client::fetchState()
{
    QDBusMessage call = QDBusMessage::createMethodCall(
        QString::fromLatin1(clockService),
        QString::fromLatin1(clockPath),
        QString::fromLatin1(clockInterface),
        QStringLiteral("GetState"));
    const QDBusMessage reply = connection_.call(call, QDBus::Block, 1500);
    if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().size() < 2) {
        connected_ = false;
        writeStatusFile();
        emit stateUpdated();
        return;
    }
    const quint32 rev = reply.arguments().at(0).toUInt();
    const QString json = reply.arguments().at(1).toString();
    applySnapshot(rev, json);
}

void Client::applySnapshot(quint32 revision, const QString& snapshotJson)
{
    const auto doc = QJsonDocument::fromJson(snapshotJson.toUtf8());
    if (!doc.isObject())
        return;
    if (connected_ && revision < revision_)
        return;

    const QJsonObject obj = doc.object();
    connected_ = true;
    revision_ = revision;
    activeApp_ = obj.value(QStringLiteral("active_app")).toString();
    activeKind_ = obj.value(QStringLiteral("active_kind")).toString(QStringLiteral("clock"));
    activeWatchface_ = obj.value(QStringLiteral("active_watchface")).toString(QStringLiteral("analog-clock"));
    activeTitle_ = obj.value(QStringLiteral("active_title")).toString(activeApp_);
    const QString bg = obj.value(QStringLiteral("active_background")).toString();
    activeBackgroundUrl_ = bg.isEmpty() ? QString{} : QStringLiteral("image://media/") + bg;
    activeBackgroundOpacity_ = obj.value(QStringLiteral("active_background_opacity")).toDouble(0.5);
    activeBaseColor_ = obj.value(QStringLiteral("active_base_color")).toString(QStringLiteral("#000000"));
    activeAccentColor_ = obj.value(QStringLiteral("active_accent_color")).toString(QStringLiteral("#ffffff"));
    activeHourColor_ = obj.value(QStringLiteral("active_hour_color")).toString(hourColor_);
    activeMinuteColor_ = obj.value(QStringLiteral("active_minute_color")).toString(minuteColor_);
    activeSecondColor_ = obj.value(QStringLiteral("active_second_color")).toString(secondColor_);
    activeInitialized_ = obj.value(QStringLiteral("active_initialized")).toBool(true);
    displayTime_ = obj.value(QStringLiteral("display_time")).toString(displayTime_);
    displayDate_ = obj.value(QStringLiteral("display_date")).toString(displayDate_);
    timezone_ = obj.value(QStringLiteral("timezone")).toString(QStringLiteral("UTC"));
    webappUrl_ = obj.value(QStringLiteral("webapp_url")).toString(webappUrl_);
    version_ = obj.value(QStringLiteral("version")).toString(version_);
    uptimeSeconds_ = obj.value(QStringLiteral("uptime_s")).toInt(uptimeSeconds_);

    QStringList versionLines;
    versionLines << QStringLiteral("hmi: %1 (ok)").arg(QStringLiteral(BEE_VERSION));
    const QJsonObject serviceVersions = obj.value(QStringLiteral("service_versions")).toObject();
    for (auto it = serviceVersions.constBegin(); it != serviceVersions.constEnd(); ++it) {
        const QJsonObject entry = it.value().toObject();
        versionLines << QStringLiteral("%1: %2 (%3)")
                            .arg(it.key(),
                                 entry.value(QStringLiteral("version")).toString(QStringLiteral("?")),
                                 entry.value(QStringLiteral("status")).toString(QStringLiteral("unknown")));
    }
    serviceVersionsText_ = versionLines.join(QLatin1Char('\n'));
    localHour_ = obj.value(QStringLiteral("local_hour")).toInt(localHour_);
    localMinute_ = obj.value(QStringLiteral("local_minute")).toInt(localMinute_);
    localSecond_ = obj.value(QStringLiteral("local_second")).toInt(localSecond_);
    localYear_ = obj.value(QStringLiteral("local_year")).toInt(localYear_);
    localMonth_ = obj.value(QStringLiteral("local_month")).toInt(localMonth_);
    localDay_ = obj.value(QStringLiteral("local_day")).toInt(localDay_);
    localDayOfWeek_ = obj.value(QStringLiteral("local_day_of_week")).toInt(localDayOfWeek_);

    volumeDesired_ = obj.value(QStringLiteral("volume_desired")).toInt(0);
    volumeActual_ = obj.value(QStringLiteral("volume_actual")).isNull()
                        ? -1
                        : obj.value(QStringLiteral("volume_actual")).toInt(-1);
    audioStatus_ = obj.value(QStringLiteral("audio_status")).toString(QStringLiteral("unavailable"));

    brightnessDesired_ = obj.value(QStringLiteral("brightness_desired")).toInt(100);
    brightnessActual_ = obj.value(QStringLiteral("brightness_actual")).isNull()
                            ? -1
                            : obj.value(QStringLiteral("brightness_actual")).toInt(-1);
    backlightStatus_ = obj.value(QStringLiteral("backlight_status")).toString(QStringLiteral("unavailable"));
    recordedOccurrences_ = obj.value(QStringLiteral("recorded_occurrences")).toInt(0);
    setupComplete_ = obj.value(QStringLiteral("setup_complete")).toBool(true);

    const QJsonObject theme = obj.value(QStringLiteral("theme")).toObject();
    if (!theme.isEmpty()) {
        hourColor_ = theme.value(QStringLiteral("hour_color")).toString(hourColor_);
        minuteColor_ = theme.value(QStringLiteral("minute_color")).toString(minuteColor_);
        secondColor_ = theme.value(QStringLiteral("second_color")).toString(secondColor_);
        pendulumBgColor_ = theme.value(QStringLiteral("pendulum_bg_color")).toString(pendulumBgColor_);
        pendulumRodColor_ = theme.value(QStringLiteral("pendulum_rod_color")).toString(pendulumRodColor_);
        pendulumBobColor_ = theme.value(QStringLiteral("pendulum_bob_color")).toString(pendulumBobColor_);
    }

    const auto bdVal = obj.value(QStringLiteral("breakdown"));
    if (bdVal.isObject()) {
        const QJsonObject bd = bdVal.toObject();
        breakdownFinished_ = bd.value(QStringLiteral("finished")).toBool(false);
        breakdownYears_ = bd.value(QStringLiteral("years")).toInt(0);
        breakdownWeeks_ = bd.value(QStringLiteral("weeks")).toInt(0);
        breakdownDaysInWeek_ = bd.value(QStringLiteral("days")).toInt(0);
        const qint64 totalDays = static_cast<qint64>(breakdownYears_) * 365 +
                                 static_cast<qint64>(breakdownWeeks_) * 7 +
                                 breakdownDaysInWeek_;
        breakdownDays_ = QString::number(totalDays);
        breakdownHours_ = QStringLiteral("%1").arg(bd.value(QStringLiteral("hours")).toInt(), 2, 10, QLatin1Char('0'));
        breakdownMinutes_ = QStringLiteral("%1").arg(bd.value(QStringLiteral("minutes")).toInt(), 2, 10, QLatin1Char('0'));
        breakdownSeconds_ = QStringLiteral("%1").arg(bd.value(QStringLiteral("seconds")).toInt(), 2, 10, QLatin1Char('0'));
        if (breakdownFinished_) {
            breakdownText_ = QStringLiteral("FINISHED");
        }
        else {
            breakdownText_ = QStringLiteral("%1y %2w %3d  %4:%5:%6")
                                 .arg(bd.value(QStringLiteral("years")).toInteger())
                                 .arg(bd.value(QStringLiteral("weeks")).toInteger())
                                 .arg(bd.value(QStringLiteral("days")).toInteger())
                                 .arg(breakdownHours_, breakdownMinutes_, breakdownSeconds_);
        }
    }
    else {
        breakdownFinished_ = false;
        breakdownText_.clear();
    }

    const QJsonObject env = obj.value(QStringLiteral("environment")).toObject();
    const auto readSensor = [&env](const QString& key, double& numericOut, const QString& suffix, int decimals) {
        const QJsonObject ch = env.value(key).toObject();
        if (ch.value(QStringLiteral("quality")).toString() == QStringLiteral("ok") &&
            !ch.value(QStringLiteral("value")).isNull()) {
            numericOut = ch.value(QStringLiteral("value")).toDouble();
            return QString::number(numericOut, 'f', decimals) + suffix;
        }
        return QStringLiteral("--") + suffix;
    };
    co2Text_ = readSensor(QStringLiteral("co2"), co2Ppm_, QStringLiteral(" ppm"), 0);
    tempText_ = readSensor(QStringLiteral("temperature"), temperatureC_, QStringLiteral(" °C"), 1);
    humidityText_ = readSensor(QStringLiteral("humidity"), humidityPct_, QStringLiteral(" %"), 0);

    const QJsonArray notifs = obj.value(QStringLiteral("notifications")).toArray();
    if (!notifs.isEmpty() && notifs.first().isObject()) {
        const QJsonObject n = notifs.first().toObject();
        toastId_ = n.value(QStringLiteral("id")).toInt(0);
        toastPriority_ = n.value(QStringLiteral("priority")).toString();
        toastTitle_ = n.value(QStringLiteral("title")).toString();
        toastBody_ = n.value(QStringLiteral("body")).toString();
    }
    else {
        toastId_ = 0;
        toastPriority_.clear();
        toastTitle_.clear();
        toastBody_.clear();
    }

    writeStatusFile();
    emit stateUpdated();
}

void Client::writeStatusFile() const
{
    if (statusFile_.isEmpty())
        return;
    const QJsonObject state{
        {QStringLiteral("connected"), connected_},
        {QStringLiteral("revision"), static_cast<int>(revision_)},
        {QStringLiteral("active_app"), activeApp_},
        {QStringLiteral("active_kind"), activeKind_},
        {QStringLiteral("display_time"), displayTime_},
        {QStringLiteral("timezone"), timezone_},
        {QStringLiteral("volume_desired"), volumeDesired_},
        {QStringLiteral("volume_actual"), volumeActual_},
        {QStringLiteral("audio_status"), audioStatus_},
        {QStringLiteral("brightness_desired"), brightnessDesired_},
        {QStringLiteral("brightness_actual"), brightnessActual_},
        {QStringLiteral("backlight_status"), backlightStatus_},
        {QStringLiteral("has_toast"), toastId_ > 0},
        {QStringLiteral("recorded_occurrences"), recordedOccurrences_},
    };
    QSaveFile file(statusFile_);
    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        file.write(QJsonDocument(state).toJson(QJsonDocument::Compact));
        file.write("\n");
        file.commit();
    }
}
