#include "gamescene.h"
#include <QApplication>
#include <QMessageBox>
#include <QFontDatabase>
#include <QRandomGenerator>
#include <QDebug>

GameScene::GameScene(QWidget* parent)
    : QWidget(parent)
{
    setFixedSize(800, 600);
    setFocusPolicy(Qt::StrongFocus);

    // Initialize game settings with defaults
    gameDuration = 60;
    moleInterval = 2;
    stayDuration = 3;

    // Initialize hole positions (3x3 grid)
    int startX = 150;
    int startY = 150;
    int spacing = 150;

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            holePositions.append(QPoint(startX + col * spacing, startY + row * spacing));
        }
    }

    // Initialize timers
    gameTimer = new QTimer(this);
    moleSpawnTimer = new QTimer(this);

    connect(gameTimer, &QTimer::timeout, this, &GameScene::updateGame);
    connect(moleSpawnTimer, &QTimer::timeout, this, &GameScene::spawnMole);

    // Initialize sound effects (placeholder - you'll need to add actual sound files)
    hitSound = new QSoundEffect(this);
    missSound = new QSoundEffect(this);
    bgMusic = new QSoundEffect(this);

    // Set colors
    backgroundColor = QColor(135, 206, 235); // Sky blue
    holeColor = QColor(139, 69, 19);         // Brown
    moleColor = QColor(128, 128, 128);       // Gray
    letterColor = Qt::white;

    initGame();
}

GameScene::~GameScene()
{
}

void GameScene::setGameSettings(int gameDuration, int moleInterval, int stayDuration)
{
    this->gameDuration = gameDuration;
    this->moleInterval = moleInterval;
    this->stayDuration = stayDuration;
}

void GameScene::initGame()
{
    remainingTime = gameDuration;
    score = 0;
    carrots = 3; // Start with 3 lives
    gameRunning = true;
    moles.clear();

    gameTimer->start(1000); // Update every second
    moleSpawnTimer->start(moleInterval * 1000); // Spawn moles at specified interval

    update();
}

void GameScene::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    drawBackground(painter);
    drawMoles(painter);
    drawUI(painter);
}

void GameScene::drawBackground(QPainter& painter)
{
    // Fill background
    painter.fillRect(rect(), backgroundColor);

    // Draw holes
    painter.setBrush(holeColor);
    painter.setPen(Qt::black);

    for (const QPoint& pos : holePositions) {
        painter.drawEllipse(pos, 40, 40);
    }
}

void GameScene::drawMoles(QPainter& painter)
{
    for (const Mole& mole : moles) {
        if (mole.isVisible) {
            QPoint pos = holePositions[mole.holeIndex];

            // Draw mole body
            painter.setBrush(moleColor);
            painter.setPen(Qt::black);
            painter.drawEllipse(pos.x() - 30, pos.y() - 50, 60, 60);

            // Draw mole face
            painter.setBrush(Qt::white);
            painter.drawEllipse(pos.x() - 15, pos.y() - 40, 10, 10); // Left eye
            painter.drawEllipse(pos.x() + 5, pos.y() - 40, 10, 10);  // Right eye

            // Draw letter sign
            painter.setBrush(Qt::white);
            painter.drawRect(pos.x() - 20, pos.y() - 80, 40, 25);

            // Draw letter
            painter.setPen(letterColor);
            QFont font = painter.font();
            font.setPointSize(14);
            font.setBold(true);
            painter.setFont(font);
            painter.drawText(pos.x() - 20, pos.y() - 80, 40, 25, Qt::AlignCenter, mole.letter);

            // Draw timer bar
            int barWidth = 40;
            int filledWidth = (mole.remainingTime * barWidth) / stayDuration;
            painter.setBrush(Qt::green);
            painter.drawRect(pos.x() - 20, pos.y() - 85, filledWidth, 3);
        }
    }
}

void GameScene::drawUI(QPainter& painter)
{
    // Draw score
    painter.setPen(Qt::black);
    QFont font = painter.font();
    font.setPointSize(16);
    painter.setFont(font);
    painter.drawText(20, 30, QString("得分: %1").arg(score));

    // Draw timer
    painter.drawText(20, 60, QString("时间: %1秒").arg(remainingTime));

    // Draw carrots (lives)
    painter.setBrush(Qt::red);
    for (int i = 0; i < carrots; ++i) {
        painter.drawEllipse(700 + i * 30, 30, 20, 20);
    }

    // Draw game instructions
    if (!gameRunning) {
        painter.fillRect(rect(), QColor(0, 0, 0, 128)); // Semi-transparent overlay

        painter.setPen(Qt::white);
        font.setPointSize(24);
        painter.setFont(font);
        painter.drawText(rect(), Qt::AlignCenter, "游戏结束!\n得分: " + QString::number(score));

        font.setPointSize(14);
        painter.setFont(font);
        painter.drawText(rect().adjusted(0, 100, 0, 0), Qt::AlignCenter, "按任意键返回主菜单");
    }
}

void GameScene::keyPressEvent(QKeyEvent* event)
{
    if (!gameRunning) {
        close();
        return;
    }

    if (event->key() >= Qt::Key_A && event->key() <= Qt::Key_Z) {
        QChar pressedChar = QChar(event->key()).toUpper();
        bool hit = false;

        for (int i = 0; i < moles.size(); ++i) {
            if (moles[i].isVisible && moles[i].letter == pressedChar) {
                // Hit!
                moles[i].isVisible = false;
                score += 10;
                hit = true;
                // Play hit sound
                break;
            }
        }

        if (!hit) {
            // Play miss sound
        }

        update();
    }
}

void GameScene::updateGame()
{
    if (!gameRunning) return;

    remainingTime--;

    // Update mole timers
    for (int i = moles.size() - 1; i >= 0; --i) {
        if (moles[i].isVisible) {
            moles[i].remainingTime--;

            if (moles[i].remainingTime <= 0) {
                // Mole escaped
                moles[i].isVisible = false;
                carrots--;

                if (carrots <= 0) {
                    gameOver();
                    return;
                }
            }
        }
    }

    if (remainingTime <= 0) {
        gameOver();
        return;
    }

    update();
}

void GameScene::spawnMole()
{
    if (!gameRunning) return;

    // Find an available hole
    QVector<int> availableHoles;
    for (int i = 0; i < holePositions.size(); ++i) {
        bool holeOccupied = false;
        for (const Mole& mole : moles) {
            if (mole.holeIndex == i && mole.isVisible) {
                holeOccupied = true;
                break;
            }
        }
        if (!holeOccupied) {
            availableHoles.append(i);
        }
    }

    if (availableHoles.isEmpty()) return;

    // Select random hole
    int holeIndex = availableHoles[QRandomGenerator::global()->bounded(availableHoles.size())];

    // Generate random letter
    QChar letter = QChar('A' + QRandomGenerator::global()->bounded(26));

    // Create new mole
    Mole newMole;
    newMole.holeIndex = holeIndex;
    newMole.letter = letter;
    newMole.remainingTime = stayDuration;
    newMole.isVisible = true;
    newMole.appearTime = QTime::currentTime();

    moles.append(newMole);
    update();
}

void GameScene::gameOver()
{
    gameRunning = false;
    gameTimer->stop();
    moleSpawnTimer->stop();
    update();
}