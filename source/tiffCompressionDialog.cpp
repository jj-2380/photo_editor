#include "../include/tiffCompressionDialog.h"

TiffCompressionDialog::TiffCompressionDialog(QWidget *parent)
    : QDialog(parent), compression(COMPRESSION_NONE), compressionLevel(1)
{
    setupUI();
}

void TiffCompressionDialog::setupUI()
{
    setWindowTitle("Настройки сжатия TIFF");
    setMinimumWidth(400);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Выбор метода сжатия
    QHBoxLayout *compressionLayout = new QHBoxLayout();
    compressionLayout->addWidget(new QLabel("Метод сжатия:"));

    compressionCombo = new QComboBox();
    compressionCombo->addItem("Без сжатия", COMPRESSION_NONE);
    compressionCombo->addItem("Deflate", COMPRESSION_DEFLATE);
    compressionCombo->addItem("LZMA", COMPRESSION_LZMA);
    compressionCombo->addItem("PackBits", COMPRESSION_PACKBITS);
    compressionCombo->addItem("LZW", COMPRESSION_LZW);
    compressionCombo->addItem("CCITT Group 3", COMPRESSION_CCITT_G3);
    compressionCombo->addItem("CCITT Group 4", COMPRESSION_CCITT_G4);
    compressionCombo->addItem("JPEG", COMPRESSION_JPEG);

    connect(compressionCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &TiffCompressionDialog::onCompressionChanged);

    compressionLayout->addWidget(compressionCombo);
    compressionLayout->addStretch();
    mainLayout->addLayout(compressionLayout);

    // Уровень сжатия/качества
    QHBoxLayout *levelLayout = new QHBoxLayout();
    levelLabel = new QLabel("Уровень сжатия:");
    levelSpinBox = new QSpinBox();
    levelSpinBox->setRange(1, 9);
    levelSpinBox->setValue(1);
    levelSpinBox->setEnabled(false);

    levelLayout->addWidget(levelLabel);
    levelLayout->addWidget(levelSpinBox);
    levelLayout->addStretch();
    mainLayout->addLayout(levelLayout);

    // Кнопки
    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    mainLayout->addWidget(buttonBox);
}

void TiffCompressionDialog::onCompressionChanged()
{
    compression = compressionCombo->currentData().toInt();

    // Настройка spinbox в зависимости от выбранного сжатия
    switch (compression)
    {
    case COMPRESSION_DEFLATE:
    case COMPRESSION_LZMA:
        levelLabel->setText("Уровень сжатия:");
        levelSpinBox->setRange(1, 9);
        levelSpinBox->setValue(1);
        levelSpinBox->setEnabled(true);
        break;
    case COMPRESSION_JPEG:
        levelLabel->setText("Качество JPEG:");
        levelSpinBox->setRange(0, 100);
        levelSpinBox->setValue(75);
        levelSpinBox->setEnabled(true);
        break;
    default:
        levelSpinBox->setEnabled(false);
        break;
    }
}
