#include "MediaImageProvider.h"

#include <QDBusMessage>
#include <QDBusUnixFileDescriptor>
#include <QFile>

MediaImageProvider::MediaImageProvider(QDBusConnection connection)
    : QQuickImageProvider(QQuickImageProvider::Image),
      connection_(std::move(connection))
{
}

QImage MediaImageProvider::requestImage(const QString& id, QSize* size, const QSize& requestedSize)
{
    QDBusMessage call = QDBusMessage::createMethodCall(
        QStringLiteral("org.bee.Clock"),
        QStringLiteral("/org/bee/Clock"),
        QStringLiteral("org.bee.Clock"),
        QStringLiteral("OpenMedia"));
    call << id;

    const QDBusMessage reply = connection_.call(call, QDBus::Block, 1500);
    if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty()) {
        return {};
    }

    const auto ufd = reply.arguments().first().value<QDBusUnixFileDescriptor>();
    if (!ufd.isValid()) {
        return {};
    }

    QFile file;
    if (!file.open(ufd.fileDescriptor(), QIODevice::ReadOnly, QFileDevice::DontCloseHandle)) {
        return {};
    }

    QImage img;
    img.loadFromData(file.readAll());
    if (size)
        *size = img.size();
    if (!img.isNull() && requestedSize.isValid()) {
        img = img.scaled(requestedSize, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    }
    return img;
}
