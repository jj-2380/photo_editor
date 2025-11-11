#include "../include/mainwindow.h"
#include "../include/filter2d.h"
#include "../include/imageinfowidget.h"
#include "../include/imagewidget.h"
#include "../include/matrixinputdialog.h"
#include "filters.cpp"
#include "../include/RGBToY.h"
#include "../include/binarizationFunction.h"
#include "../include/tiffCompressionDialog.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QApplication>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QStatusBar>
#include <QImageWriter>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), kernel(nullptr), matrixSize(0)
{
    defaultImage = QImage(400, 300, QImage::Format_RGB32);
    defaultImage.fill(Qt::white);
    filteredImage = defaultImage;

    defaultImageWidget = new ImageWidget(&defaultImage, this);
    filteredImageWidget = new ImageWidget(&filteredImage, this);
    defaultImageWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    filteredImageWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    defaultImageWidget->setMinimumSize(200, 150);
    filteredImageWidget->setMinimumSize(200, 150);

    createActions();
    createMenus();
    createTools();
    setupUI();
}

MainWindow::~MainWindow()
{
    if (kernel != nullptr)
        delete[] kernel;
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);

    QHBoxLayout *centralLayout = new QHBoxLayout();

    centralLayout->addWidget(defaultImageWidget, 1);
    centralLayout->addWidget(filteredImageWidget, 1);

    centralWidget->setLayout(centralLayout);
    setCentralWidget(centralWidget);
    setWindowTitle("Image editor");
    resize(800, 500);
}

void MainWindow::createMenus()
{
    // Menus
    fileMenu = menuBar()->addMenu("&File");
    toolsMenu = menuBar()->addMenu("&Tools");
    menuBar()->addAction(showInfo);

    // fileMenu
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    // toolsMenu
    toolsMenu->addAction(customFilterAction);
    toolsMenu->addAction(toMonochromaticAction);
    toolsMenu->addAction(toBinaryImageAction);
}

void MainWindow::createTools()
{
    toolBar = addToolBar("Main ToolBar");
    toolBar->addAction(openAction);
    toolBar->addAction(saveAction);
    toolBar->addSeparator();

    QToolButton *filterButton = new QToolButton(toolBar);
    filterButton->setText("Filters");
    filterButton->setPopupMode(QToolButton::InstantPopup);
    filterButton->setFixedWidth(110);

    QMenu *filterMenu = new QMenu(filterButton);
    filterMenu->addAction("Blur 3x3");
    filterMenu->addAction("Blur 5x5");
    filterMenu->addAction("Gaussian Blur 3x3");
    filterMenu->addAction("Gaussian Blur 5x5");
    filterMenu->addAction("Sharpen 3x3");
    filterMenu->addAction("Sharpen 5x5");
    filterMenu->addAction(customFilterAction);

    connect(filterMenu, &QMenu::triggered, [filterButton, this](QAction *action)
            { filterButton->setText(action->text());
              this->selectedFilter = action->text(); });

    filterButton->setMenu(filterMenu);

    toolBar->addWidget(filterButton);

    toolBar->addAction(applyFilterAction);
    toolBar->addAction(cancelAction);
}

void MainWindow::createActions()
{
    // Actions для меню файлов
    openAction = new QAction("&Open file", this);
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::loadImage);

    saveAction = new QAction("&Save file", this);
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveImage);

    exitAction = new QAction("&Exit", this);
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    // Action для открытия окна информации
    showInfo = new QAction("&Info", this);
    showInfo->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_I));
    connect(showInfo, &QAction::triggered, this, &MainWindow::displayInfoWindow);

    // Action для применения фильтра
    applyFilterAction = new QAction("Apply", this);
    applyFilterAction->setShortcut(QKeySequence(Qt::Key_Return));
    connect(applyFilterAction, &QAction::triggered, this, &MainWindow::applyFilter);

    customFilterAction = new QAction("Custom Filter", this);
    customFilterAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_F));
    connect(customFilterAction, &QAction::triggered, this, &MainWindow::openCustomFilterDialog);

    toMonochromaticAction = new QAction("Transform to &MC", this);
    connect(toMonochromaticAction, &QAction::triggered, this, &MainWindow::formatSelectionToMonochromatic);

    toBinaryImageAction = new QAction("Tranform to BI", this);
    connect(toBinaryImageAction, &QAction::triggered, this, &MainWindow::formatSelectionToBinaryImage);

    cancelAction = new QAction("Cancel", this);
    connect(cancelAction, &QAction::triggered, [this]()
            {
                this->filteredImage = defaultImage;
                filteredImageWidget->setImage(&filteredImage); });
}

void MainWindow::applyFilter()
{
    if (filteredImage.isNull())
    {
        QMessageBox::warning(this, "Внимание", "Ошибка при чтении файла");
        return;
    }

    if (selectedFilter == "Blur 3x3")
        filter2D(filteredImage, Blur3, 3, 3);
    else if (selectedFilter == "Blur 5x5")
        filter2D(filteredImage, Blur5, 5, 5);
    else if (selectedFilter == "Gaussian Blur 3x3")
        filter2D(filteredImage, Gaussian_Blur3, 3, 3);
    else if (selectedFilter == "Gaussian Blur 5x5")
        filter2D(filteredImage, Gaussian_Blur5, 5, 5);
    else if (selectedFilter == "Sharpen 3x3")
        filter2D(filteredImage, Sharpen3, 3, 3);
    else if (selectedFilter == "Sharpen 5x5")
        filter2D(filteredImage, Sharpen5, 5, 5);
    else if (selectedFilter == "Custom Filter")
        filter2D(filteredImage, kernel, matrixSize, matrixSize);

    filteredImageWidget->setImage(&filteredImage);
}

void MainWindow::formatSelectionToMonochromatic()
{
    QDialog dialog;
    dialog.setWindowTitle("Изменения формата");
    dialog.setMinimumSize(300, 200);

    // Создаем основной layout
    QVBoxLayout *mainLayout = new QVBoxLayout(&dialog);

    // Добавляем заголовок
    QLabel *label = new QLabel("Выберите способ:");
    mainLayout->addWidget(label);

    // Создаем радио-кнопки для выбора режима
    QRadioButton *mode1Radio = new QRadioButton("МСЭ-R BT.601-7");
    QRadioButton *mode2Radio = new QRadioButton("МСЭ-R BT.709-6");

    // Группируем радио-кнопки
    QButtonGroup *buttonGroup = new QButtonGroup(&dialog);
    buttonGroup->addButton(mode1Radio);
    buttonGroup->addButton(mode2Radio);

    // Добавляем радио-кнопки в layout
    mainLayout->addWidget(mode1Radio);
    mainLayout->addWidget(mode2Radio);

    // Добавляем растягивающееся пространство
    mainLayout->addStretch();

    // Создаем layout для кнопок
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    // Создаем кнопки
    QPushButton *cancelButton = new QPushButton("Отмена");
    QPushButton *okButton = new QPushButton("OK");
    okButton->setDefault(true);

    // Добавляем кнопки в layout
    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(okButton);

    // Добавляем кнопочный layout в основной
    mainLayout->addLayout(buttonLayout);

    // Устанавливаем режим по умолчанию
    mode1Radio->setChecked(true);

    // Подключаем сигналы кнопок
    QObject::connect(okButton, &QPushButton::clicked, [&]()
                     {
        if (mode1Radio->isChecked()) {
            transformIntoMonochromatic(0.299, 0.587, 0.114);
        } else if (mode2Radio->isChecked()) {
            transformIntoMonochromatic(0.2126, 0.7152, 0.0722);
        }
        dialog.accept(); });

    QObject::connect(cancelButton, &QPushButton::clicked, [&dialog]()
                     { dialog.reject(); });

    dialog.exec();
}

void MainWindow::formatSelectionToBinaryImage()
{
    QDialog dialog;
    dialog.setWindowTitle("Бинаризация изображения");
    dialog.setMinimumSize(300, 200);

    // Создаем основной layout
    QVBoxLayout *mainLayout = new QVBoxLayout(&dialog);

    // Добавляем заголовок
    QLabel *label = new QLabel("Выберите алгоритм:");
    mainLayout->addWidget(label);

    // Создаем радио-кнопки для выбора режима
    QRadioButton *mode1Radio = new QRadioButton("Оцу");
    QRadioButton *mode2Radio = new QRadioButton("Хуанга");
    QRadioButton *mode3Radio = new QRadioButton("Ниблака");
    QRadioButton *mode4Radio = new QRadioButton("ИСОМАД");

    // Группируем радио-кнопки
    QButtonGroup *buttonGroup = new QButtonGroup(&dialog);
    buttonGroup->addButton(mode1Radio);
    buttonGroup->addButton(mode2Radio);
    buttonGroup->addButton(mode3Radio);
    buttonGroup->addButton(mode4Radio);

    // Добавляем радио-кнопки в layout
    mainLayout->addWidget(mode1Radio);
    mainLayout->addWidget(mode2Radio);
    mainLayout->addWidget(mode3Radio);
    mainLayout->addWidget(mode4Radio);

    // Добавляем растягивающееся пространство
    mainLayout->addStretch();

    // Создаем layout для кнопок
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    // Создаем кнопки
    QPushButton *cancelButton = new QPushButton("Отмена");
    QPushButton *okButton = new QPushButton("OK");
    okButton->setDefault(true);

    // Добавляем кнопки в layout
    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(okButton);

    // Добавляем кнопочный layout в основной
    mainLayout->addLayout(buttonLayout);

    // Устанавливаем режим по умолчанию
    mode1Radio->setChecked(true);

    // Подключаем сигналы кнопок
    QObject::connect(okButton, &QPushButton::clicked, [mode1Radio, mode2Radio, mode3Radio, mode4Radio, &dialog, this]()
                     {
        if (mode1Radio->isChecked()) {
            binarizationFunction(this->filteredImage, algorithmOtsu(this->filteredImage));
        } else if (mode2Radio->isChecked()) {
            binarizationFunction(this->filteredImage, algorithmHuang(this->filteredImage));
        } else if (mode3Radio->isChecked()) {
            algorithmNiblack(this->filteredImage);
        } else if (mode4Radio->isChecked()) {
            binarizationFunction(this->filteredImage, algorithmISODATA(this->filteredImage));
        }
        filteredImageWidget->setImage(&filteredImage);
        dialog.accept(); });

    QObject::connect(cancelButton, &QPushButton::clicked, [&dialog]()
                     { dialog.reject(); });

    dialog.exec();
}

void MainWindow::loadImage()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "Открыть файл", "",
                                                    "Images (*.png *.jpg *.jpeg *.bmp *.gif)");

    if (!fileName.isEmpty())
    {
        QImage loadedImage(fileName);
        if (!loadedImage.isNull())
        {
            defaultImage = loadedImage;
            filteredImage = loadedImage;
            defaultImageWidget->setImage(&defaultImage);
            filteredImageWidget->setImage(&defaultImage);
        }
        else
        {
            QMessageBox::warning(this, "Внимание", "Ошибка при чтении файла");
        }
    }
}

void MainWindow::saveImage()
{
    if (filteredImage.isNull())
    {
        QMessageBox::warning(this, "Ошибка", "Изображение не выбрано");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Выберите файл для сохранения",
                                                    "",
                                                    "PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp);;TIFF (*.tif *.tiff)");

    if (fileName.isEmpty())
        return;

    bool success = false;

    if (fileName.endsWith(".tif", Qt::CaseInsensitive) ||
        fileName.endsWith(".tiff", Qt::CaseInsensitive))
    {

        TiffCompressionDialog dialog(this);

        bool isMonochrome = (filteredImage.format() == QImage::Format_Mono ||
                             filteredImage.format() == QImage::Format_MonoLSB);
        bool isGrayscale = (filteredImage.format() == QImage::Format_Grayscale8 ||
                            filteredImage.format() == QImage::Format_Grayscale16);

        if (isMonochrome)
        {
            for (int i = 0; i < dialog.compressionCombo->count(); ++i)
            {
                int comp = dialog.compressionCombo->itemData(i).toInt();
                bool enabled = (comp == COMPRESSION_NONE ||
                                comp == COMPRESSION_CCITT_G3 ||
                                comp == COMPRESSION_CCITT_G4 ||
                                comp == COMPRESSION_PACKBITS ||
                                comp == COMPRESSION_DEFLATE ||
                                comp == COMPRESSION_LZMA);
                QStandardItemModel *model = qobject_cast<QStandardItemModel *>(dialog.compressionCombo->model());
                if (model)
                {
                    QStandardItem *item = model->item(i);
                    item->setEnabled(enabled);
                }
            }
        }
        else if (isGrayscale)
        {
            for (int i = 0; i < dialog.compressionCombo->count(); ++i)
            {
                int comp = dialog.compressionCombo->itemData(i).toInt();
                bool enabled = (comp != COMPRESSION_JPEG);
                QStandardItemModel *model = qobject_cast<QStandardItemModel *>(dialog.compressionCombo->model());
                if (model)
                {
                    QStandardItem *item = model->item(i);
                    item->setEnabled(enabled);
                }
            }
        }

        if (dialog.exec() == QDialog::Accepted)
        {
            int compression = dialog.getCompression();
            int level = dialog.getCompressionLevel();

            success = saveTiffWithCompression(fileName, compression, level);
        }
    }
    else
    {
        success = filteredImage.save(fileName);
    }

    if (success)
    {
        statusBar()->showMessage("Изображение сохранено", 3000);
    }
    else
    {
        QMessageBox::warning(this, "Внимание", "Ошибка сохранения изображения");
    }
}

//bool MainWindow::saveTiffWithCompression(const QString &fileName, int compression, int level)
//{
//    QImage saveImage = filteredImage;
//
//    if ((compression == COMPRESSION_CCITT_G3 || compression == COMPRESSION_CCITT_G4) &&
//        saveImage.format() != QImage::Format_Mono &&
//        saveImage.format() != QImage::Format_MonoLSB)
//    {
//        if (saveImage.format() != QImage::Format_Grayscale8)
//        {
//            RGBToY(saveImage, 0.299, 0.587, 0.114);
//        }
//        QImage monoImage = saveImage.convertToFormat(QImage::Format_Mono);
//        saveImage = monoImage;
//    }
//
//    QImageWriter writer(fileName);
//    writer.setFormat("tiff");
//
//    writer.setCompression(compression);
//
//    if (compression == COMPRESSION_JPEG)
//    {
//        writer.setQuality(level);
//    }
//    else if (compression == COMPRESSION_DEFLATE || compression == COMPRESSION_LZMA)
//    {
//        writer.setCompression(compression);
//    }
//
//    return writer.write(saveImage);
//}

bool MainWindow::saveTiffWithCompression(const QString& fileName, int compression, int level)
{
    // Преобразуем изображение в подходящий формат
    QImage imageToSave = filteredImage;

    if (compression == COMPRESSION_JPEG) {
        // Для JPEG: убираем альфа-канал и конвертируем в RGB
        if (imageToSave.hasAlphaChannel()) {
            imageToSave = imageToSave.convertToFormat(QImage::Format_RGB32);
        }
    }
    else if (compression == COMPRESSION_CCITT_G3 || compression == COMPRESSION_CCITT_G4) {
        // Для факс-сжатия: в монохромное
        if (!imageToSave.isGrayscale()) {
            imageToSave = imageToSave.convertToFormat(QImage::Format_Grayscale8);
        }
        imageToSave = imageToSave.convertToFormat(QImage::Format_Mono);
    }

    // Используем QImageWriter с явными настройками
    QImageWriter writer(fileName);
    writer.setFormat("tiff");

    // Устанавливаем параметры сжатия
    if (compression != COMPRESSION_NONE) {
        writer.setCompression(compression);
    }

    if (compression == COMPRESSION_JPEG) {
        writer.setQuality(level);

        // Дополнительные настройки для JPEG в TIFF
        writer.setText("TIFFTAG_JPEGQUALITY", QString::number(level));
    }

    bool result = writer.write(imageToSave);

    // Если не сработало, сохраняем без сжатия
    if (!result) {
        return imageToSave.save(fileName, "TIFF");
    }

    return result;
}
void MainWindow::displayInfoWindow()
{
    ImageInfoDialog dialog(defaultImage, this);
    dialog.exec();
}

void MainWindow::openCustomFilterDialog()
{
    MatrixInputDialog dialog(this);

    if (dialog.exec() == QDialog::Accepted)
    {
        if (kernel != nullptr)
            delete[] kernel;

        kernel = dialog.getMatrix();
        matrixSize = dialog.getMatrixSize();

        QString matrixInfo;
        matrixInfo += QString("Получена матрица %1x%1:\n").arg(matrixSize);

        for (int i = 0; i < matrixSize; i++)
        {
            for (int j = 0; j < matrixSize; j++)
            {
                matrixInfo += QString("%1 ").arg(kernel[i * matrixSize + j], 0, 'f', 2);
            }
            matrixInfo += "\n";
        }

        // Показываем информацию о матрице
        QMessageBox::information(this, "Матрица получена", matrixInfo);
    }
}

void MainWindow::transformIntoMonochromatic(double rWeight, double gWeight, double bWeight)
{
    if (filteredImage.isNull())
    {
        QMessageBox::warning(this, "Внимание", "Ошибка при чтении файла");
        return;
    }
    RGBToY(filteredImage, rWeight, gWeight, bWeight);
    filteredImageWidget->setImage(&filteredImage);
}