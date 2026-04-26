#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include <QMainWindow>
#include <QMouseEvent>
#include "shield.hpp"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void on_loadJsonButton_clicked();

private:
    Ui::MainWindow *ui;
    void addToCorrectTable(const Shield& s);
    void addToErrorTable(const Shield& s, const QString& error);
    void saveErrorsToFile(const QList<QPair<Shield, QString>>& errors);
};

#endif // MAINWINDOW_HPP