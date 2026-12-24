#pragma once

#include <QBuffer>
#include <QByteArray>
#include <QDBusConnection>
#include <QImage>
#include <QMovie>
#include <QQuickPaintedItem>
#include <QString>

#include <memory>

// Circular-clipped static/animated (GIF) image renderer using QPainter so it works
// identically under both QT_QUICK_BACKEND=software (simulator) and eglfs (target).
// Loads media bytes directly from org.bee.Clock.OpenMedia(name) via D-Bus FD.
class RoundAnimatedImage : public QQuickPaintedItem
{
    Q_OBJECT
    Q_PROPERTY(QString source READ source WRITE setSource NOTIFY sourceChanged)

  public:
    explicit RoundAnimatedImage(QQuickItem* parent = nullptr);

    static void setBusConnection(const QDBusConnection& connection);

    QString source() const
    {
        return source_;
    }
    void setSource(const QString& source);

    void paint(QPainter* painter) override;

  signals:
    void sourceChanged();

  private:
    void reloadMedia();
    void stopMovie();

    static QDBusConnection s_connection;

    QString source_;
    QByteArray rawBytes_;
    QBuffer buffer_;
    std::unique_ptr<QMovie> movie_;
    QImage staticImage_;
};
