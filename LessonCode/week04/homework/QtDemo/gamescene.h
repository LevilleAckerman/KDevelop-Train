#pragma once
#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <QWidget>
#include <QTimer>
#include <QTime>
#include <QKeyEvent>
#include <QPainter>
#include <QVector>
#include <QSoundEffect>

struct Mole {
    int holeIndex;
    QChar letter;
    int remainingTime;
    bool isVisible;
    QTime appearTime;
};

class GameScene : public QWidget
{
    Q_OBJECT

public:
    explicit GameScene(QWidget* parent = nullptr);
    ~GameScene();

    void setGameSettings(int gameDuration, int moleInterval, int stayDuration);

protected:
    void paintEvent(QPaintEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private slots:
    void updateGame();
    void spawnMole();

private:
    void initGame();
    void drawBackground(QPainter& painter);
    void drawMoles(QPainter& painter);
    void drawUI(QPainter& painter);
    void gameOver();

    // Game settings
    int gameDuration;      // Total game time in seconds
    int moleInterval;      // Time between mole appearances in seconds
    int stayDuration;      // How long mole stays visible in seconds

    // Game state
    int remainingTime;
    int score;
    int carrots;           // Lives
    bool gameRunning;
    QTimer* gameTimer;
    QTimer* moleSpawnTimer;

    // Game elements
    QVector<Mole> moles;
    QVector<QPoint> holePositions;

    // Resources
    QSoundEffect* hitSound;
    QSoundEffect* missSound;
    QSoundEffect* bgMusic;

    // Colors
    QColor backgroundColor;
    QColor holeColor;
    QColor moleColor;
    QColor letterColor;
};

#endif // GAMESCENE_H