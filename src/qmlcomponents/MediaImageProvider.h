#pragma once

#include <QDBusConnection>
#include <QQuickImageProvider>

// Streams media images directly from org.bee.Clock.OpenMedia(name) -> FD
// so QML can render image://media/<name> without copying the media library to disk.
class MediaImageProvider : public QQuickImageProvider
{
  public:
    explicit MediaImageProvider(QDBusConnection connection);

    QImage requestImage(const QString& id, QSize* size, const QSize& requestedSize) override;

  private:
    QDBusConnection connection_;
};
