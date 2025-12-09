#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

// Только предварительные объявления
class GameLogic;
class GameBoard;
class QTimer;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onPlayerBoardClicked(const QPoint& cell);
    void onEnemyBoardClicked(const QPoint& cell);
    void onStartGameClicked();
    void onResetGameClicked();
    void onAITurn();
    void onPlayerShipPlaced(bool success, const QPoint& position);
    void onAutoPlaceClicked();
    void onOrientationChanged(bool horizontal);

private:
    void setupGame();
    void updateStatus();
    void autoPlaceShips(int player);
    bool tryPlaceShip(int player, int size, int orientation, const QPoint& position);
    void updateShipPlacementUI();

    Ui::MainWindow *ui;
    GameLogic* m_gameLogic;
    GameBoard* m_playerBoard;
    GameBoard* m_enemyBoard;
    QTimer* m_aiTimer;

    QVector<int> m_shipsToPlace;
    int m_currentShipIndex;
    int m_currentOrientation;
    bool m_isPlacing;
};

#endif // MAINWINDOW_H
