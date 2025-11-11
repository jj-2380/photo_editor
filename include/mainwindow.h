#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QImage>
#include <QDialog>
#include <QToolBar>
#include <QToolButton>

#include "imageinfowidget.h"
#include "imagewidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void applyFilter();
    void loadImage();
    void saveImage();
    void displayInfoWindow();
    void openCustomFilterDialog();
    void formatSelectionToMonochromatic();
    void formatSelectionToBinaryImage();

private:
    void setupUI();
    void createMenus();
    void createTools();
    void createActions();
    void transformIntoMonochromatic(double rWeight, double gWeight, double bWeight);
    bool saveTiffWithCompression(const QString &fileName, int compression, int level);

    // Menu:
    QMenu *fileMenu;
    QMenu *toolsMenu;

    // ToolBar
    QToolBar *toolBar;

    // Actions
    QAction *cancelAction;
    QAction *openAction;
    QAction *saveAction;
    QAction *applyFilterAction;
    QAction *exitAction;
    QAction *showInfo;
    QAction *customFilterAction;
    QAction *toMonochromaticAction;
    QAction *toBinaryImageAction;

    // Виджеты для отрисовки изображений
    ImageWidget *defaultImageWidget;
    ImageWidget *filteredImageWidget;

    // Изображения
    QImage defaultImage;
    QImage filteredImage;

    QString selectedFilter = "Blur 3x3";
    double *kernel;
    int matrixSize;
};

#endif // MAINWINDOW_H