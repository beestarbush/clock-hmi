#include "RoundAnimatedImage.h"

#include <QDBusMessage>
#include <QDBusUnixFileDescriptor>
#include <QFile>
#include <QPainter>
#include <QPainterPath>

QDBusConnection RoundAnimatedImage::s_connection = QDBusConnection::sessionBus();

void RoundAnimatedImage::setBusConnection(const QDBusConnection& connection)
{
    s_connection = connection;
}

RoundAnimatedImage::RoundAnimatedImage(QQuickItem* parent)
    : QQuickPaintedItem(parent)
{
    setAntialiasing(true);
}

void RoundAnimatedImage::setSource(const QString& source)
{
    if (source_ == source)
        return;
    source_ = source;
    emit sourceChanged();
    reloadMedia();
}

void RoundAnimatedImage::stopMovie()
{
    if (movie_) {
        movie_->stop();
        movie_.reset();
    }
    if (buffer_.isOpen()) {
        buffer_.close();
    }
    rawBytes_.clear();
    staticImage_ = QImage{};
}

void RoundAnimatedImage::reloadMedia()
{
    stopMovie();
    if (source_.isEmpty()) {
        update();
        return;
    }

    QString mediaName = source_;
    const QString prefix = QStringLiteral("image://media/");
    if (mediaName.startsWith(prefix)) {
        mediaName = mediaName.mid(prefix.size());
    }

    QDBusMessage call = QDBusMessage::createMethodCall(
        QStringLiteral("org.bee.Clock"),
        QStringLiteral("/org/bee/Clock"),
        QStringLiteral("org.bee.Clock"),
        QStringLiteral("OpenMedia"));
    call << mediaName;

    const QDBusMessage reply = s_connection.call(call, QDBus::Block, 1500);
    if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty()) {
        update();
        return;
    }

    const auto ufd = reply.arguments().first().value<QDBusUnixFileDescriptor>();
    if (!ufd.isValid()) {
        update();
        return;
    }

    QFile file;
    if (!file.open(ufd.fileDescriptor(), QIODevice::ReadOnly, QFileDevice::DontCloseHandle)) {
        update();
        return;
    }
    rawBytes_ = file.readAll();
    if (rawBytes_.isEmpty()) {
        update();
        return;
    }

    buffer_.setData(rawBytes_);
    buffer_.open(QIODevice::ReadOnly);

    auto movie = std::make_unique<QMovie>(&buffer_);
    if (movie->isValid() && movie->frameCount() > 1) {
        connect(movie.get(), &QMovie::frameChanged, this, [this](int) {
            update();
        });
        movie->start();
        movie_ = std::move(movie);
    }
    else {
        staticImage_.loadFromData(rawBytes_);
    }
    update();
}

void RoundAnimatedImage::paint(QPainter* painter)
{
    const QImage frame = movie_ ? movie_->currentImage() : staticImage_;
    if (frame.isNull() || width() <= 0 || height() <= 0) {
        return;
    }

    painter->save();
    painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform, true);

    QPainterPath clip;
    clip.addEllipse(boundingRect());
    painter->setClipPath(clip);

    // PreserveAspectCrop fill of the circular area.
    const QSize targetSize = boundingRect().size().toSize();
    const QImage scaled = frame.scaled(targetSize, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    const int x = (scaled.width() - targetSize.width()) / 2;
    const int y = (scaled.height() - targetSize.height()) / 2;
    painter->drawImage(QPointF(0, 0), scaled, QRect(x, y, targetSize.width(), targetSize.height()));
    painter->restore();
}
