#include "../include/filter2d.h"
#include <QColor>
#include <algorithm>
#include <cmath>
#include <QDebug>

void filter2D(QImage &image, double *kernel, int kWidth, int kHeight)
{
    // Проверка не пустое ли изображение
    if (image.isNull())
        return;

    // Получение размеров изображения
    int imageWidth = image.width(), imageHeight = image.height();

    // Радиусы ядра
    int kWidthRad = kWidth / 2, kHeightRad = kHeight / 2;

    // Создание копии изображения
    QImage tmpImage = image.copy();

    // Расчет суммы ядра
    // double kernelSum = 0.0;
    // for (int i = 0; i < kWidth * kHeight; ++i)
    //    kernelSum += kernel[i];
    // bool needNormalize = (kernelSum != 0 && kernelSum != 1 && std::abs(kernelSum) > 1e-6);

    // Обработка пикселей
    for (int x = 0; x < imageWidth; ++x)
    {
        for (int y = 0; y < imageHeight; ++y)
        {
            double red = 0.0, green = 0.0, blue = 0.0;

            for (int xShift = 0; xShift < kWidth; ++xShift)
            {
                for (int yShift = 0; yShift < kHeight; ++yShift)
                {
                    // Расчет координат пикселей для умножения на соответствующие веса
                    int px = x + xShift - kWidthRad, py = y + yShift - kHeightRad;

                    // Проверка не выходит ли пиксель за границу
                    if (px >= 0 && px < imageWidth && py >= 0 && py < imageHeight)
                    {
                        // Получение цвета
                        QColor color = tmpImage.pixelColor(px, py);

                        // Получение веса
                        double weight = kernel[kWidth * yShift + xShift];

                        // Сохранение вкалада пикселя
                        red += color.red() * weight;
                        green += color.green() * weight;
                        blue += color.blue() * weight;
                    }
                }
            }

            // проверка необходимости нормирования
            /*if (false)
            {
                red /= kernelSum;
                green /= kernelSum;
                blue /= kernelSum;
            }*/

            // Востановление необходимых границ
            red = std::clamp(red, 0.0, 255.0);
            green = std::clamp(green, 0.0, 255.0);
            blue = std::clamp(blue, 0.0, 255.0);

            image.setPixelColor(x, y, QColor(static_cast<int>(std::round(red)), static_cast<int>(std::round(green)), static_cast<int>(std::round(blue))));
        }
    }
}