#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void startGame();
    void showSettings();
    void exitGame();

private:
    void setupUI();

    QWidget* centralWidget;
    QVBoxLayout* mainLayout;
    QLabel* titleLabel;
    QPushButton* startButton;
    QPushButton* settingsButton;
    QPushButton* exitButton;
};

#endif // MAINWINDOW_H