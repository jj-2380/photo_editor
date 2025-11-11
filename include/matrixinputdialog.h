#ifndef MATRIXINPUTDIALOG_H
#define MATRIXINPUTDIALOG_H

#include <QDialog>
#include <QSpinBox>
#include <QLineEdit>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QMessageBox>

class MatrixInputDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MatrixInputDialog(QWidget *parent = nullptr);
    virtual ~MatrixInputDialog() = default;

    double *getMatrix() const;
    int getMatrixSize() const;

private slots:
    void onSizeChanged(int size);
    void validateAndAccept();

private:
    void setupUI();
    void createMatrixInputs();
    void clearMatrixInputs();
    bool validateMatrix();
    void cleanupMatrix();

    QSpinBox *sizeSpinBox;
    QWidget *matrixInputWidget;
    QGridLayout *matrixLayout;
    QDialogButtonBox *buttonBox;

    std::vector<std::vector<QLineEdit *>> matrixInputs;
    double *matrix;
    int matrixSize;
};

#endif // MATRIXINPUTDIALOG_H