#pragma once

#include <QDBusConnection>
#include <QDBusServiceWatcher>
#include <QJsonObject>
#include <QObject>
#include <QString>

// Stateless QtDBus view adapter for the QML HMI.
// Owns no product rules: subscribes to org.bee.Clock before fetching the initial snapshot,
// ignores out-of-order revisions, resynchronizes on core restart, and forwards user actions
// through Dispatch().
class Client : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool connected READ connected NOTIFY stateUpdated)
    Q_PROPERTY(quint32 revision READ revision NOTIFY stateUpdated)
    Q_PROPERTY(QString activeApp READ activeApp NOTIFY stateUpdated)
    Q_PROPERTY(QString activeKind READ activeKind NOTIFY stateUpdated)
    Q_PROPERTY(QString activeWatchface READ activeWatchface NOTIFY stateUpdated)
    Q_PROPERTY(QString activeTitle READ activeTitle NOTIFY stateUpdated)
    Q_PROPERTY(QString activeBackgroundUrl READ activeBackgroundUrl NOTIFY stateUpdated)
    Q_PROPERTY(double activeBackgroundOpacity READ activeBackgroundOpacity NOTIFY stateUpdated)
    Q_PROPERTY(QString activeBaseColor READ activeBaseColor NOTIFY stateUpdated)
    Q_PROPERTY(QString activeAccentColor READ activeAccentColor NOTIFY stateUpdated)
    Q_PROPERTY(QString activeHourColor READ activeHourColor NOTIFY stateUpdated)
    Q_PROPERTY(QString activeMinuteColor READ activeMinuteColor NOTIFY stateUpdated)
    Q_PROPERTY(QString activeSecondColor READ activeSecondColor NOTIFY stateUpdated)
    Q_PROPERTY(bool activeInitialized READ activeInitialized NOTIFY stateUpdated)
    Q_PROPERTY(QString displayTime READ displayTime NOTIFY stateUpdated)
    Q_PROPERTY(QString displayDate READ displayDate NOTIFY stateUpdated)
    Q_PROPERTY(QString timezone READ timezone NOTIFY stateUpdated)
    Q_PROPERTY(QString webappUrl READ webappUrl NOTIFY stateUpdated)
    Q_PROPERTY(QString version READ version NOTIFY stateUpdated)
    Q_PROPERTY(QString serviceVersionsText READ serviceVersionsText NOTIFY stateUpdated)
    Q_PROPERTY(int uptimeSeconds READ uptimeSeconds NOTIFY stateUpdated)
    Q_PROPERTY(int localHour READ localHour NOTIFY stateUpdated)
    Q_PROPERTY(int localMinute READ localMinute NOTIFY stateUpdated)
    Q_PROPERTY(int localSecond READ localSecond NOTIFY stateUpdated)
    Q_PROPERTY(int localYear READ localYear NOTIFY stateUpdated)
    Q_PROPERTY(int localMonth READ localMonth NOTIFY stateUpdated)
    Q_PROPERTY(int localDay READ localDay NOTIFY stateUpdated)
    Q_PROPERTY(int localDayOfWeek READ localDayOfWeek NOTIFY stateUpdated)
    Q_PROPERTY(int volumeDesired READ volumeDesired NOTIFY stateUpdated)
    Q_PROPERTY(int volumeActual READ volumeActual NOTIFY stateUpdated)
    Q_PROPERTY(QString audioStatus READ audioStatus NOTIFY stateUpdated)
    Q_PROPERTY(int brightnessDesired READ brightnessDesired NOTIFY stateUpdated)
    Q_PROPERTY(int brightnessActual READ brightnessActual NOTIFY stateUpdated)
    Q_PROPERTY(QString backlightStatus READ backlightStatus NOTIFY stateUpdated)
    Q_PROPERTY(QString breakdownText READ breakdownText NOTIFY stateUpdated)
    Q_PROPERTY(int breakdownYears READ breakdownYears NOTIFY stateUpdated)
    Q_PROPERTY(int breakdownWeeks READ breakdownWeeks NOTIFY stateUpdated)
    Q_PROPERTY(int breakdownDaysInWeek READ breakdownDaysInWeek NOTIFY stateUpdated)
    Q_PROPERTY(QString breakdownDays READ breakdownDays NOTIFY stateUpdated)
    Q_PROPERTY(QString breakdownHours READ breakdownHours NOTIFY stateUpdated)
    Q_PROPERTY(QString breakdownMinutes READ breakdownMinutes NOTIFY stateUpdated)
    Q_PROPERTY(QString breakdownSeconds READ breakdownSeconds NOTIFY stateUpdated)
    Q_PROPERTY(bool breakdownFinished READ breakdownFinished NOTIFY stateUpdated)
    Q_PROPERTY(bool setupComplete READ setupComplete NOTIFY stateUpdated)
    Q_PROPERTY(QString hourColor READ hourColor NOTIFY stateUpdated)
    Q_PROPERTY(QString minuteColor READ minuteColor NOTIFY stateUpdated)
    Q_PROPERTY(QString secondColor READ secondColor NOTIFY stateUpdated)
    Q_PROPERTY(QString pendulumBgColor READ pendulumBgColor NOTIFY stateUpdated)
    Q_PROPERTY(QString pendulumRodColor READ pendulumRodColor NOTIFY stateUpdated)
    Q_PROPERTY(QString pendulumBobColor READ pendulumBobColor NOTIFY stateUpdated)
    Q_PROPERTY(QString co2Text READ co2Text NOTIFY stateUpdated)
    Q_PROPERTY(QString tempText READ tempText NOTIFY stateUpdated)
    Q_PROPERTY(QString humidityText READ humidityText NOTIFY stateUpdated)
    Q_PROPERTY(double co2Ppm READ co2Ppm NOTIFY stateUpdated)
    Q_PROPERTY(double temperatureC READ temperatureC NOTIFY stateUpdated)
    Q_PROPERTY(double humidityPct READ humidityPct NOTIFY stateUpdated)
    Q_PROPERTY(bool hasToast READ hasToast NOTIFY stateUpdated)
    Q_PROPERTY(int toastId READ toastId NOTIFY stateUpdated)
    Q_PROPERTY(QString toastPriority READ toastPriority NOTIFY stateUpdated)
    Q_PROPERTY(QString toastTitle READ toastTitle NOTIFY stateUpdated)
    Q_PROPERTY(QString toastBody READ toastBody NOTIFY stateUpdated)
    Q_PROPERTY(int recordedOccurrences READ recordedOccurrences NOTIFY stateUpdated)

  public:
    Client(QDBusConnection connection, QString statusFile, QObject* parent = nullptr);

    bool connected() const
    {
        return connected_;
    }
    quint32 revision() const
    {
        return revision_;
    }
    QString activeApp() const
    {
        return activeApp_;
    }
    QString activeKind() const
    {
        return activeKind_;
    }
    QString activeWatchface() const
    {
        return activeWatchface_;
    }
    QString activeTitle() const
    {
        return activeTitle_;
    }
    QString activeBackgroundUrl() const
    {
        return activeBackgroundUrl_;
    }
    double activeBackgroundOpacity() const
    {
        return activeBackgroundOpacity_;
    }
    QString activeBaseColor() const
    {
        return activeBaseColor_;
    }
    QString activeAccentColor() const
    {
        return activeAccentColor_;
    }
    QString activeHourColor() const
    {
        return activeHourColor_;
    }
    QString activeMinuteColor() const
    {
        return activeMinuteColor_;
    }
    QString activeSecondColor() const
    {
        return activeSecondColor_;
    }
    bool activeInitialized() const
    {
        return activeInitialized_;
    }
    QString displayTime() const
    {
        return displayTime_;
    }
    QString displayDate() const
    {
        return displayDate_;
    }
    QString timezone() const
    {
        return timezone_;
    }
    QString webappUrl() const
    {
        return webappUrl_;
    }
    QString version() const
    {
        return version_;
    }
    QString serviceVersionsText() const
    {
        return serviceVersionsText_;
    }
    int uptimeSeconds() const
    {
        return uptimeSeconds_;
    }
    int localHour() const
    {
        return localHour_;
    }
    int localMinute() const
    {
        return localMinute_;
    }
    int localSecond() const
    {
        return localSecond_;
    }
    int localYear() const
    {
        return localYear_;
    }
    int localMonth() const
    {
        return localMonth_;
    }
    int localDay() const
    {
        return localDay_;
    }
    int localDayOfWeek() const
    {
        return localDayOfWeek_;
    }
    int volumeDesired() const
    {
        return volumeDesired_;
    }
    int volumeActual() const
    {
        return volumeActual_;
    }
    QString audioStatus() const
    {
        return audioStatus_;
    }
    int brightnessDesired() const
    {
        return brightnessDesired_;
    }
    int brightnessActual() const
    {
        return brightnessActual_;
    }
    QString backlightStatus() const
    {
        return backlightStatus_;
    }
    QString breakdownText() const
    {
        return breakdownText_;
    }
    int breakdownYears() const
    {
        return breakdownYears_;
    }
    int breakdownWeeks() const
    {
        return breakdownWeeks_;
    }
    int breakdownDaysInWeek() const
    {
        return breakdownDaysInWeek_;
    }
    QString breakdownDays() const
    {
        return breakdownDays_;
    }
    QString breakdownHours() const
    {
        return breakdownHours_;
    }
    QString breakdownMinutes() const
    {
        return breakdownMinutes_;
    }
    QString breakdownSeconds() const
    {
        return breakdownSeconds_;
    }
    bool breakdownFinished() const
    {
        return breakdownFinished_;
    }
    bool setupComplete() const
    {
        return setupComplete_;
    }
    QString hourColor() const
    {
        return hourColor_;
    }
    QString minuteColor() const
    {
        return minuteColor_;
    }
    QString secondColor() const
    {
        return secondColor_;
    }
    QString pendulumBgColor() const
    {
        return pendulumBgColor_;
    }
    QString pendulumRodColor() const
    {
        return pendulumRodColor_;
    }
    QString pendulumBobColor() const
    {
        return pendulumBobColor_;
    }
    QString co2Text() const
    {
        return co2Text_;
    }
    QString tempText() const
    {
        return tempText_;
    }
    QString humidityText() const
    {
        return humidityText_;
    }
    double co2Ppm() const
    {
        return co2Ppm_;
    }
    double temperatureC() const
    {
        return temperatureC_;
    }
    double humidityPct() const
    {
        return humidityPct_;
    }
    bool hasToast() const
    {
        return toastId_ > 0;
    }
    int toastId() const
    {
        return toastId_;
    }
    QString toastPriority() const
    {
        return toastPriority_;
    }
    QString toastTitle() const
    {
        return toastTitle_;
    }
    QString toastBody() const
    {
        return toastBody_;
    }
    int recordedOccurrences() const
    {
        return recordedOccurrences_;
    }

    Q_INVOKABLE bool setVolume(int percent);
    Q_INVOKABLE bool setBrightness(int percent);
    Q_INVOKABLE bool nextApp();
    Q_INVOKABLE bool prevApp();
    Q_INVOKABLE bool dismissToast();
    Q_INVOKABLE bool setThemeColor(const QString& key, const QString& hexColor);
    Q_INVOKABLE bool updateActiveAppColor(const QString& key, const QString& hexColor);
    Q_INVOKABLE bool startSetup();
    Q_INVOKABLE bool completeSetup();
    Q_INVOKABLE bool refreshDiagnostics();
    Q_INVOKABLE bool refreshSensors();

  signals:
    void stateUpdated();
    void ticked(bool tickPhase);

  private slots:
    void onServiceRegistered(const QString& serviceName);
    void onServiceUnregistered(const QString& serviceName);
    void onStateChanged(quint32 revision);
    void onTimeChanged(qulonglong timestamp, qulonglong uptime, const QString& display);

  private:
    bool dispatchJson(const QJsonObject& cmd);
    void fetchState();
    void applySnapshot(quint32 revision, const QString& snapshotJson);
    void writeStatusFile() const;

    QDBusConnection connection_;
    QString statusFile_;
    QDBusServiceWatcher watcher_;
    bool connected_ = false;
    quint32 revision_ = 0;
    QString activeApp_;
    QString activeKind_ = QStringLiteral("clock");
    QString activeWatchface_ = QStringLiteral("analog-clock");
    QString activeTitle_;
    QString activeBackgroundUrl_;
    double activeBackgroundOpacity_ = 0.5;
    QString activeBaseColor_ = QStringLiteral("#000000");
    QString activeAccentColor_ = QStringLiteral("#ffffff");
    QString activeHourColor_ = QStringLiteral("#995000");
    QString activeMinuteColor_ = QStringLiteral("#005099");
    QString activeSecondColor_ = QStringLiteral("#009950");
    bool activeInitialized_ = true;
    QString displayTime_ = QStringLiteral("--:--:--");
    QString displayDate_ = QStringLiteral("----/--/--");
    QString timezone_ = QStringLiteral("UTC");
    QString webappUrl_ = QStringLiteral("http://bee-clock.local/");
    QString version_ = QStringLiteral("0.0.0-unknown");
    QString serviceVersionsText_ = QStringLiteral("hmi: 0.0.0-unknown (ok)");
    int uptimeSeconds_ = 0;
    int localHour_ = 0;
    int localMinute_ = 0;
    int localSecond_ = 0;
    int localYear_ = 0;
    int localMonth_ = 0;
    int localDay_ = 0;
    int localDayOfWeek_ = 0;
    int volumeDesired_ = 0;
    int volumeActual_ = -1;
    QString audioStatus_ = QStringLiteral("unavailable");
    int brightnessDesired_ = 100;
    int brightnessActual_ = -1;
    QString backlightStatus_ = QStringLiteral("unavailable");
    QString breakdownText_;
    int breakdownYears_ = 0;
    int breakdownWeeks_ = 0;
    int breakdownDaysInWeek_ = 0;
    QString breakdownDays_ = QStringLiteral("0");
    QString breakdownHours_ = QStringLiteral("00");
    QString breakdownMinutes_ = QStringLiteral("00");
    QString breakdownSeconds_ = QStringLiteral("00");
    bool breakdownFinished_ = false;
    bool setupComplete_ = true;
    QString hourColor_ = QStringLiteral("#995000");
    QString minuteColor_ = QStringLiteral("#005099");
    QString secondColor_ = QStringLiteral("#009950");
    QString pendulumBgColor_ = QStringLiteral("#333333");
    QString pendulumRodColor_ = QStringLiteral("#000000");
    QString pendulumBobColor_ = QStringLiteral("#009950");
    bool tickPhase_ = false;
    QString co2Text_ = QStringLiteral("-- ppm");
    QString tempText_ = QStringLiteral("-- °C");
    QString humidityText_ = QStringLiteral("-- %");
    double co2Ppm_ = 0.0;
    double temperatureC_ = 0.0;
    double humidityPct_ = 0.0;
    int toastId_ = 0;
    QString toastPriority_;
    QString toastTitle_;
    QString toastBody_;
    int recordedOccurrences_ = 0;
};
