#include "../include/imageinfowidget.h"
#include <QImage>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QPushButton>

ImageInfoDialog::ImageInfoDialog(const QImage &image, QWidget *parent)
    : QDialog(parent)
{
    setupUI();
    setWindowTitle("Информация об изображении");
    resize(400, 300);

    m_infoText->setPlainText(getImageInfo(image));
}

void ImageInfoDialog::setupUI()
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    m_infoText = new QTextEdit(this);
    m_infoText->setReadOnly(true);

    QPushButton *closeButton = new QPushButton("Закрыть", this);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);

    layout->addWidget(m_infoText);
    layout->addWidget(closeButton);
}

QString ImageInfoDialog::getImageInfo(const QImage &image)
{
    QString info;

    if (image.isNull())
    {
        info = "Изображение не загружено или повреждено!";
        return info;
    }

    info += "=== ИНФОРМАЦИЯ ОБ ИЗОБРАЖЕНИИ ===\n\n";
    info += QString("Размер: %1 x %2 пикселей\n").arg(image.width()).arg(image.height());
    info += QString("Глубина цвета: %1 бит\n").arg(image.depth());
    info += QString("Размер в памяти: %1 байт\n").arg(image.sizeInBytes());
    info += QString("Формат: %1\n").arg(getFormatName(image.format()));
    info += QString("Альфа-канал: %1\n").arg(image.hasAlphaChannel() ? "Да" : "Нет");

    // Дополнительная информация
    info += "\n=== ДОПОЛНИТЕЛЬНО ===\n";
    info += QString("Байт на линию: %1\n").arg(image.bytesPerLine());
    info += QString("Размер в КБ: %1\n").arg(image.sizeInBytes() / 1024.0, 0, 'f', 2);

    return info;
}

QString ImageInfoDialog::getFormatName(QImage::Format format)
{
    switch (format)
    {
    case QImage::Format_Invalid:
        return "Invalid";
    case QImage::Format_Mono:
        return "Mono";
    case QImage::Format_MonoLSB:
        return "MonoLSB";
    case QImage::Format_Indexed8:
        return "Indexed8";
    case QImage::Format_RGB32:
        return "RGB32";
    case QImage::Format_ARGB32:
        return "ARGB32";
    case QImage::Format_ARGB32_Premultiplied:
        return "ARGB32_Premultiplied";
    case QImage::Format_RGB16:
        return "RGB16";
    case QImage::Format_RGB888:
        return "RGB888";
    case QImage::Format_RGB444:
        return "RGB444";
    case QImage::Format_ARGB4444_Premultiplied:
        return "ARGB4444_Premultiplied";
    case QImage::Format_RGB555:
        return "RGB555";
    case QImage::Format_ARGB8555_Premultiplied:
        return "ARGB8555_Premultiplied";
    case QImage::Format_RGB666:
        return "RGB666";
    case QImage::Format_ARGB6666_Premultiplied:
        return "ARGB6666_Premultiplied";
    case QImage::Format_Grayscale8:
        return "Grayscale8";
    case QImage::Format_Grayscale16:
        return "Grayscale16";
    default:
        return QString("Unknown (%1)").arg((int)format);
    }
}