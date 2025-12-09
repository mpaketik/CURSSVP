#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>

class GameLogic;

class GameBoard : public QWidget
{
    Q_OBJECT  // <-- ДОЛЖЕН БЫТЬ!

public:
    explicit GameBoard(QWidget *parent = nullptr, int player = 1);
    ~GameBoard();

    void setGameLogic(GameLogic* logic);
    void setShowShips(bool show);
    void setInteractive(bool interactive);
    bool isInteractive() const;
    bool tryPlaceShip(int size, int orientation, const QPoint& position);

signals:  // <-- СЕКЦИЯ СИГНАЛОВ
    void cellClicked(const QPoint& cell);
    void shipPlaced(bool success, const QPoint& position);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    static const int CELL_SIZE = 30;
    static const int GRID_SIZE = 10;

    void drawGrid(QPainter& painter);
    void drawShips(QPainter& painter);
    void drawShots(QPainter& painter);
    QRect cellRect(const QPoint& cell) const;
    QPoint cellAtPos(const QPoint& pos) const;

    GameLogic* m_gameLogic;
    int m_player;
    bool m_showShips;
    bool m_interactive;
};

#endif // GAMEBOARD_H
