#include "../include/imagewidget.h"

ImageWidget::ImageWidget(const QImage *image, QWidget *parent)
    : QWidget(parent)
{
    imagePixmap = QPixmap::fromImage(*image);

    // Создаем метку для изображения
    imageLabel = new QLabel(this);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setStyleSheet("border: 1px solid gray;");
    imageLabel->setScaledContents(false);
    imageLabel->setMinimumSize(100, 100);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(imageLabel);
    layout->setContentsMargins(0, 0, 0, 0); // Убираем отступы
    setLayout(layout);

    setMinimumSize(200, 150);

    // Первоначальное отображение
    updateImage();
}

void ImageWidget::setImage(const QImage *image)
{
    imagePixmap = QPixmap::fromImage(*image);
    updateImage();
}

void ImageWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    updateImage();
}

void ImageWidget::updateImage()
{
    if (imagePixmap.isNull())
        return;

    // Получаем актуальный размер QLabel (который теперь растягивается)
    QSize labelSize = imageLabel->size();

    // Масштабируем с сохранением пропорций
    QPixmap scaled = imagePixmap.scaled(
        labelSize,
        Qt::KeepAspectRatio,       // Сохраняем пропорции
        Qt::SmoothTransformation); // Сглаживание

    imageLabel->setPixmap(scaled);
}