#include "mainwindow.hpp"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QHeaderView>
#include <QMouseEvent>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Настройка таблицы "Корректные"
    ui->tableCorrect->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableCorrect->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableCorrect->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableCorrect->setFocusPolicy(Qt::NoFocus);
    ui->tableCorrect->horizontalHeader()->setStretchLastSection(true);

    // Настройка таблицы "Ошибки"
    ui->tableErrors->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableErrors->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableErrors->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableErrors->setFocusPolicy(Qt::NoFocus);
    ui->tableErrors->horizontalHeader()->setStretchLastSection(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    QWidget *clickedWidget = childAt(event->pos());

    // Если кликнули не на таблицу — снимаем выделение
    if (clickedWidget != ui->tableCorrect && clickedWidget != ui->tableErrors) {
        ui->tableCorrect->clearSelection();
        ui->tableErrors->clearSelection();
    }

    QMainWindow::mousePressEvent(event);
}

void MainWindow::on_loadJsonButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Открыть JSON", "", "JSON (*.json)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл.");
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        QMessageBox::warning(this, "Ошибка", "Файл должен содержать массив объектов JSON.");
        return;
    }

    QJsonArray array = doc.array();

    // Очищаем таблицы
    ui->tableCorrect->setRowCount(0);
    ui->tableErrors->setRowCount(0);

    QList<QPair<Shield, QString>> errorList;

    for (int i = 0; i < array.size(); ++i) {
        QJsonObject obj = array[i].toObject();
        Shield s = Shield::fromJson(obj);

        if (s.isValid()) {
            addToCorrectTable(s);
        } else {
            QString err = s.errorMessage();
            addToErrorTable(s, err);
            errorList.append(qMakePair(s, err));
        }
    }

    // Сохраняем битые в отдельный файл
    if (!errorList.isEmpty()) {
        saveErrorsToFile(errorList);
        QMessageBox::information(this, "Готово",
                                 QString("Загружено: %1 корректных, %2 с ошибками.\nБитые сохранены в errors.json")
                                     .arg(ui->tableCorrect->rowCount())
                                     .arg(ui->tableErrors->rowCount()));
    } else {
        QMessageBox::information(this, "Готово", "Все объекты корректны!");
    }
}

void MainWindow::addToCorrectTable(const Shield& s)
{
    int row = ui->tableCorrect->rowCount();
    ui->tableCorrect->insertRow(row);

    QTableWidgetItem *item0 = new QTableWidgetItem(s.name);
    QTableWidgetItem *item1 = new QTableWidgetItem(s.description);
    QTableWidgetItem *item2 = new QTableWidgetItem(QString::number(s.defenseFactor));
    QTableWidgetItem *item3 = new QTableWidgetItem(s.defenseType);

    ui->tableCorrect->setItem(row, 0, item0);
    ui->tableCorrect->setItem(row, 1, item1);
    ui->tableCorrect->setItem(row, 2, item2);
    ui->tableCorrect->setItem(row, 3, item3);
}

void MainWindow::addToErrorTable(const Shield& s, const QString& error)
{
    int row = ui->tableErrors->rowCount();
    ui->tableErrors->insertRow(row);

    QTableWidgetItem *item0 = new QTableWidgetItem(s.name);
    QTableWidgetItem *item1 = new QTableWidgetItem(s.description);
    QTableWidgetItem *item2 = new QTableWidgetItem(QString::number(s.defenseFactor));
    QTableWidgetItem *item3 = new QTableWidgetItem(s.defenseType);
    QTableWidgetItem *item4 = new QTableWidgetItem(error);

    ui->tableErrors->setItem(row, 0, item0);
    ui->tableErrors->setItem(row, 1, item1);
    ui->tableErrors->setItem(row, 2, item2);
    ui->tableErrors->setItem(row, 3, item3);
    ui->tableErrors->setItem(row, 4, item4);
}

void MainWindow::saveErrorsToFile(const QList<QPair<Shield, QString>>& errors)
{
    QJsonArray array;
    for (const auto& pair : errors) {
        QJsonObject obj = pair.first.toJson();
        obj["error"] = pair.second;
        array.append(obj);
    }

    QFile file("errors.json");
    if (file.open(QIODevice::WriteOnly)) {
        QJsonDocument doc(array);
        file.write(doc.toJson());
        file.close();
    }
}