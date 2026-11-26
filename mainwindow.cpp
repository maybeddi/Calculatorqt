#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QDebug" // для отладки (вывод в консоль)
// логика калькулятора,он приводит в действие все то, что описано в файле .h(пример: свзязывание кнопок,обработка нажатий )
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setupConnections(); //сюда подключаем сигналы к слотам
    // настройка QLCDNumber
    ui->lcdNumber->display(0); // 0 при старте
    ui->lcdNumber->setDigitCount(15); // максимальное кол-во цифр на экране
    ui->lcdNumber->setSegmentStyle(QLCDNumber:: Filled); // стиль заполненный

}
MainWindow::~MainWindow() // деструктор
{
    delete ui;
}
void MainWindow::setupConnections()
{
    // список указателей на кнопки
    QList<QPushButton*> digitButtons = { ui->pushButton0, ui->pushButton1, ui->pushButton2,
        ui->pushButton3, ui->pushButton4, ui->pushButton5,
        ui->pushButton6, ui->pushButton7, ui->pushButton8, ui->pushButton9
    };
// перебираем список указателей на кнопки ОТ 0-9 и через лямбду подключаем сигнал clicked
    for(int i = 0; i < digitButtons.size();++i){
        int digit = i;

        connect(digitButtons[i],&QPushButton::clicked,
                this, [this, digit](){
                    onDigitClicked(digit);
        });

    }
    // подключение сигнала clicked для операций
    connect(ui->pushButtonPlus,&QPushButton::clicked,
            this,[this](){onOperationClicked("+"); });
    connect(ui->pushButtonMinus,&QPushButton::clicked,
            this,[this](){onOperationClicked("-"); });
    connect(ui->pushButtonMultiply,&QPushButton::clicked,
            this,[this](){onOperationClicked("*"); });
    connect(ui->pushButtonDivide,&QPushButton::clicked,
            this,[this](){onOperationClicked("/"); });
    connect(ui->pushButtonPercent,&QPushButton::clicked,
            this,[this](){onOperationClicked("%"); });

    //особые кнопки
    connect(ui->pushButtonDot,&QPushButton::clicked,
            this,&MainWindow::onDotClicked);
    connect(ui->pushButtonDelete,&QPushButton::clicked,
            this,&MainWindow::onDeleteClicked);
    connect(ui->pushButtonEquals,&QPushButton::clicked,
            this,&MainWindow::onEqualsClicked);

}
// реализация слотов
void MainWindow::onDigitClicked(int digit){
    if (newInput) {
        displayString = QString::number(digit);
        newInput = false;
    } else {
        if (displayString == "0") {
            displayString = QString::number(digit);
        } else if (displayString.length() < ui->lcdNumber->digitCount()) {
            displayString += QString::number(digit);
        }
    }
    ui->lcdNumber->display(displayString);

    qDebug() << "[DEBUG] Нажата цифра:" << digit << "строка:" << displayString;
}

void MainWindow::onOperationClicked(const QString &op){
    currentValue = displayString.toDouble();  // "12.5" -> 12.5, "12." -> 12.0
    currentOperation = op;
    newInput = true;                          // следующая цифра начнёт новое число

    qDebug() << "[DEBUG] Операция:" << op << "первое число:" << currentValue;
}

void MainWindow::onEqualsClicked(){
    double secondValue = displayString.toDouble();
    double rezult = 0.0;

    if (currentOperation == "+") {
        rezult = currentValue + secondValue;
    } else if (currentOperation == "-") {
        rezult = currentValue - secondValue;
    } else if (currentOperation == "*") {
        rezult = currentValue * secondValue;
    } else if (currentOperation == "/") {
        if (secondValue == 0.0) {
            displayString = "0";
            ui->lcdNumber->display(displayString);
            qDebug() << "[Error] Деление на ноль!";
            return;
        }
        rezult = currentValue / secondValue;
    } else if (currentOperation == "%") {
        rezult = currentValue * secondValue / 100.0;
    } else {
        qDebug() << "[WARNING] Операция не нажата.";
        return;
    }

    displayString = QString::number(rezult);  // результат в строку
    ui->lcdNumber->display(displayString);
    currentValue = rezult;
    newInput = true;                          // после "=" новая цифра начинает новое число

    qDebug() << "[DEBUG] Результат:" << rezult;
}

void MainWindow::onDeleteClicked(){
    displayString = "0";
    currentValue = 0.0;
    currentOperation = "";
    newInput = true;

    ui->lcdNumber->display(displayString);
    qDebug() << "[DEBUG] Очистили экран";
}

void MainWindow::onDotClicked(){
    if (newInput) {
        displayString = "0.";
        newInput = false;
    } else {
        if (displayString.contains('.')) {
            qDebug() << "[DEBUG] Точка уже добавлена";
            return;
        }
        displayString += ".";
    }
    ui->lcdNumber->display(displayString);

    qDebug() << "[DEBUG] Добавлена точка, строка:" << displayString;
}

