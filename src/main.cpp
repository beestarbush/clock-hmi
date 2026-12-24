#include "Client.h"
#include "qmlcomponents/MediaImageProvider.h"
#include "qmlcomponents/QrCodeItem.h"
#include "qmlcomponents/RoundAnimatedImage.h"

#include <QCommandLineOption>
#include <QCommandLineParser>
#include <QDBusConnection>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTimer>
#include <QUrl>

#include <iostream>

int main(int argc, char* argv[])
{
    QGuiApplication app(argc, argv);

    QCommandLineParser parser;
    parser.addHelpOption();
    const QCommandLineOption busOption(QStringLiteral("bus"), QStringLiteral("system or session"), QStringLiteral("bus"), QStringLiteral("system"));
    const QCommandLineOption statusOption(QStringLiteral("status-file"),
                                          QStringLiteral("Write observed HMI view state as JSON"),
                                          QStringLiteral("path"));
    const QCommandLineOption setVolumeOption(QStringLiteral("set-volume"),
                                             QStringLiteral("Dispatch initial volume command"),
                                             QStringLiteral("percent"));
    parser.addOption(busOption);
    parser.addOption(statusOption);
    parser.addOption(setVolumeOption);
    parser.process(app);

    const QString busName = parser.value(busOption);
    QDBusConnection connection = busName == QStringLiteral("session")
                                     ? QDBusConnection::sessionBus()
                                     : QDBusConnection::systemBus();
    if (!connection.isConnected()) {
        std::cerr << "clock-hmi: failed to connect to D-Bus\n";
        return 1;
    }

    Client client(connection, parser.value(statusOption));
    RoundAnimatedImage::setBusConnection(connection);
    qmlRegisterType<RoundAnimatedImage>("BeeMedia", 1, 0, "RoundAnimatedImage");
    qmlRegisterType<QrCodeItem>("BeeMedia", 1, 0, "QrCode");

    QQmlApplicationEngine engine;
    engine.addImportPath(QStringLiteral(BEE_HMI_QML_ROOT));
    engine.addImageProvider(QStringLiteral("media"), new MediaImageProvider(connection));
    engine.rootContext()->setContextProperty(QStringLiteral("clockClient"), &client);
    engine.load(QUrl::fromLocalFile(QStringLiteral(BEE_HMI_QML_PATH)));
    if (engine.rootObjects().isEmpty()) {
        std::cerr << "clock-hmi: failed to load QML watchface\n";
        return 1;
    }

    if (parser.isSet(setVolumeOption)) {
        bool ok = false;
        const int vol = parser.value(setVolumeOption).toInt(&ok);
        if (!ok || !client.setVolume(vol)) {
            std::cerr << "clock-hmi: set-volume dispatch failed\n";
            return 1;
        }
    }

    return app.exec();
}
