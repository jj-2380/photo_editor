#include "../include/matrixinputdialog.h"
#include <QDebug>

MatrixInputDialog::MatrixInputDialog(QWidget *parent)
    : QDialog(parent), matrix(nullptr), matrixSize(3)
{
    setupUI();
}

double *MatrixInputDialog::getMatrix() const
{
    return matrix;
}

int MatrixInputDialog::getMatrixSize() const
{
    return matrixSize;
}

void MatrixInputDialog::setupUI()
{
    setWindowTitle("Ввод матрицы фильтра");
    setMinimumWidth(400);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Размер матрицы
    QHBoxLayout *sizeLayout = new QHBoxLayout();
    sizeLayout->addWidget(new QLabel("Размер матрицы (нечетный):"));

    sizeSpinBox = new QSpinBox();
    sizeSpinBox->setRange(1, 15);
    sizeSpinBox->setValue(3);
    sizeSpinBox->setSingleStep(2);
    connect(sizeSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &MatrixInputDialog::onSizeChanged);

    sizeLayout->addWidget(sizeSpinBox);
    sizeLayout->addStretch();
    mainLayout->addLayout(sizeLayout);

    // Контейнер для ввода матрицы
    matrixInputWidget = new QWidget();
    matrixLayout = new QGridLayout(matrixInputWidget);
    mainLayout->addWidget(matrixInputWidget);

    // Кнопки
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &MatrixInputDialog::validateAndAccept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    mainLayout->addWidget(buttonBox);

    // Создаем начальную матрицу 3x3
    onSizeChanged(3);
}

void MatrixInputDialog::cleanupMatrix()
{
    if (matrix != nullptr)
    {
        delete[] matrix; // Освобождаем память
        matrix = nullptr;
    }
}

void MatrixInputDialog::onSizeChanged(int size)
{
    if (size % 2 == 0)
    {
        sizeSpinBox->setValue(size + 1);
        return;
    }

    matrixSize = size;
    clearMatrixInputs();
    createMatrixInputs();
}

void MatrixInputDialog::clearMatrixInputs()
{
    QLayoutItem *child;
    while ((child = matrixLayout->takeAt(0)) != nullptr)
    {
        delete child->widget();
        delete child;
    }
    matrixInputs.clear();
}

void MatrixInputDialog::createMatrixInputs()
{
    matrixInputs.resize(matrixSize);

    // Пример заполнения для разных размеров матриц
    for (int i = 0; i < matrixSize; ++i)
    {
        for (int j = 0; j < matrixSize; ++j)
        {
            QLineEdit *input = new QLineEdit();
            input->setMaximumWidth(60);
            input->setAlignment(Qt::AlignCenter);

            // Заполняем начальными значениями
            input->setText("0.0");

            input->setPlaceholderText("0.0");
            matrixLayout->addWidget(input, i, j);
            matrixInputs[i].push_back(input);
        }
    }

    if (matrixSize >= 3)
    {
        int center = matrixSize / 2;
        matrixInputs[center][center]->setFocus();
        matrixInputs[center][center]->selectAll();
    }
}

void MatrixInputDialog::validateAndAccept()
{
    if (!validateMatrix())
    {
        QMessageBox::warning(this, "Ошибка",
                             "Пожалуйста, проверьте введенные данные.\n"
                             "Все поля должны содержать числовые значения.");
        return;
    }

    accept();
}

bool MatrixInputDialog::validateMatrix()
{
    // Очищаем старую матрицу
    cleanupMatrix();

    // Выделяем память для новой матрицы
    int totalSize = matrixSize * matrixSize;
    matrix = new double[totalSize];

    for (int i = 0; i < matrixSize; ++i)
    {
        for (int j = 0; j < matrixSize; ++j)
        {
            bool ok;
            double value = matrixInputs[i][j]->text().toFloat(&ok);

            if (!ok)
            {
                matrixInputs[i][j]->setStyleSheet("background-color: #FFE6E6;");
                cleanupMatrix(); // Очищаем в случае ошибки
                return false;
            }
            else
            {
                matrixInputs[i][j]->setStyleSheet("");
                // Сохраняем в линейный массив (row-major order)
                matrix[i * matrixSize + j] = value;
            }
        }
    }

    return true;
}