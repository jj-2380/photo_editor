#ifndef IMAGEWIDGET_H
#define IMAGEWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QPixmap>

class ImageWidget : public QWidget
{
    Q_OBJECT

public:
    ImageWidget(const QImage *imege, QWidget *parent = nullptr);

    void setImage(const QImage *image);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void updateImage();

    QLabel *imageLabel;
    QPixmap imagePixmap;
};

#endif // IMAGEWIDGET_H