#ifndef IMAGEINFODIALOG_H
#define IMAGEINFODIALOG_H

#include <QDialog>

class QImage;
class QTextEdit;

class ImageInfoDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ImageInfoDialog(const QImage &image, QWidget *parent = nullptr);

private:
    void setupUI();
    QString getImageInfo(const QImage &image);
    QString getFormatName(QImage::Format format);

    QTextEdit *m_infoText;
};

#endif // IMAGEINFODIALOG_H