#pragma once

#include <QQuickPaintedItem>
#include <QString>

// Renders a standards-compliant, scannable QR code using libqrencode + QPainter
// so it works identically under both software rendering and eglfs.
class QrCodeItem : public QQuickPaintedItem
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)

  public:
    explicit QrCodeItem(QQuickItem* parent = nullptr);

    QString text() const
    {
        return text_;
    }
    void setText(const QString& text);

    void paint(QPainter* painter) override;

  signals:
    void textChanged();

  private:
    QString text_;
};
