#include "QrCodeItem.h"

#include <qrencode.h>

#include <QPainter>

#include <algorithm>
#include <memory>

QrCodeItem::QrCodeItem(QQuickItem* parent)
    : QQuickPaintedItem(parent)
{
}

void QrCodeItem::setText(const QString& text)
{
    if (text_ == text)
        return;
    text_ = text;
    emit textChanged();
    update();
}

void QrCodeItem::paint(QPainter* painter)
{
    if (text_.isEmpty() || width() <= 0 || height() <= 0)
        return;

    const QByteArray utf8 = text_.toUtf8();
    std::unique_ptr<QRcode, decltype(&QRcode_free)> qr{
        QRcode_encodeString(utf8.constData(), 0, QR_ECLEVEL_M, QR_MODE_8, 1),
        QRcode_free};
    if (!qr || qr->width <= 0)
        return;

    const int quietModules = 2;
    const int totalModules = qr->width + quietModules * 2;
    const double side = std::min(width(), height());
    const double cell = side / static_cast<double>(totalModules);
    const double offsetX = (width() - side) / 2.0;
    const double offsetY = (height() - side) / 2.0;

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, false);
    painter->fillRect(QRectF(offsetX, offsetY, side, side), Qt::white);

    painter->setPen(Qt::NoPen);
    painter->setBrush(Qt::black);
    for (int y = 0; y < qr->width; ++y) {
        for (int x = 0; x < qr->width; ++x) {
            if (qr->data[y * qr->width + x] & 1) {
                painter->drawRect(QRectF(offsetX + (x + quietModules) * cell,
                                         offsetY + (y + quietModules) * cell,
                                         cell + 0.5,
                                         cell + 0.5));
            }
        }
    }
    painter->restore();
}
