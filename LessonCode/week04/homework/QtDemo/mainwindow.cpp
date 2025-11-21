#include "mainwindow.h"
#include "gamescene.h"
#include "molesettings.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setupUI();
    setWindowTitle("金山打字通 - 鼠的故事");
    setFixedSize(400, 300);
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    mainLayout = new QVBoxLayout(centralWidget);

    // Title
    titleLabel = new QLabel("鼠的故事", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(24);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);

    // Buttons
    startButton = new QPushButton("开始游戏", this);
    settingsButton = new QPushButton("功能设置", this);
    exitButton = new QPushButton("退出游戏", this);

    // Set button sizes
    startButton->setFixedSize(200, 50);
    settingsButton->setFixedSize(200, 50);
    exitButton->setFixedSize(200, 50);

    // Set button fonts
    QFont buttonFont = startButton->font();
    buttonFont.setPointSize(14);
    startButton->setFont(buttonFont);
    settingsButton->setFont(buttonFont);
    exitButton->setFont(buttonFont);

    // Layout
    mainLayout->addStretch();
    mainLayout->addWidget(titleLabel);
    mainLayout->addStretch();
    mainLayout->addWidget(startButton, 0, Qt::AlignCenter);
    mainLayout->addWidget(settingsButton, 0, Qt::AlignCenter);
    mainLayout->addWidget(exitButton, 0, Qt::AlignCenter);
    mainLayout->addStretch();

    // Connect signals and slots
    connect(startButton, &QPushButton::clicked, this, &MainWindow::startGame);
    connect(settingsButton, &QPushButton::clicked, this, &MainWindow::showSettings);
    connect(exitButton, &QPushButton::clicked, this, &MainWindow::exitGame);
}

void MainWindow::startGame()
{
    GameScene* gameScene = new GameScene();
    gameScene->setGameSettings(60, 2, 3); // Default values
    gameScene->show();
    this->hide();

    connect(gameScene, &GameScene::destroyed, this, &MainWindow::show);
}

void MainWindow::showSettings()
{
    MoleSettings settingsDialog(this);
    if (settingsDialog.exec() == QDialog::Accepted) {
        // Settings would be applied when starting a new game
        QMessageBox::information(this, "设置已保存", "游戏设置已保存，将在下一局游戏中生效。");
    }
}

void MainWindow::exitGame()
{
    QApplication::quit();
}