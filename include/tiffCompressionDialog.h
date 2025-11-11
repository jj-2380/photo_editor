#ifndef TIFFCOMPRESSIONDIALOG_H
#define TIFFCOMPRESSIONDIALOG_H

#include <QImage>
#include <QComboBox>
#include <QComboBox>
#include <QSpinBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDialogButtonBox>
#include <QDialog>

class TiffCompressionDialog : public QDialog
{
    Q_OBJECT
public:
    explicit TiffCompressionDialog(QWidget *parent = nullptr);
    int getCompression() const { return compression; }
    int getCompressionLevel() const { return compressionLevel; }

    QComboBox *compressionCombo;
    QSpinBox *levelSpinBox;
    QLabel *levelLabel;
    int compression;
    int compressionLevel;

private slots:
    void onCompressionChanged();

private:
    void setupUI();
};

enum TiffCompression
{
    COMPRESSION_NONE = 1,
    COMPRESSION_DEFLATE = 8,
    COMPRESSION_LZMA = 34925,
    COMPRESSION_PACKBITS = 32773,
    COMPRESSION_LZW = 5,
    COMPRESSION_CCITT_G3 = 3,
    COMPRESSION_CCITT_G4 = 4,
    COMPRESSION_JPEG = 7
};

#endif // TIFFCOMPRESSIONDIALOG_H