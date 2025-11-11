#ifndef FILTER2D_H
#define FILTER2D_H

#include <QImage>

void filter2D(QImage &image, double *kernel, int kWidth, int kHeight);

#endif // FILTER2D_H