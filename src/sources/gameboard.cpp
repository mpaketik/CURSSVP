#include "headers/gameboard.h"
#include "headers/gamelogic.h"
#include "headers/ship.h"
#include <QDebug>

GameBoard::GameBoard(QWidget *parent, int player)
    : QWidget(parent), m_gameLogic(nullptr), m_player(player),
      m_showShips(false), m_interactive(false)
{
    setFixedSize(CELL_SIZE * GRID_SIZE, CELL_SIZE * GRID_SIZE);
}

GameBoard::~GameBoard()
{
}

void GameBoard::setGameLogic(GameLogic* logic)
{
    m_gameLogic = logic;
}

void GameBoard::setShowShips(bool show)
{
    m_showShips = show;
    update();
}

void GameBoard::setInteractive(bool interactive)
{
    m_interactive = interactive;
}

bool GameBoard::isInteractive() const
{
    return m_interactive;
}

bool GameBoard::tryPlaceShip(int size, int orientation, const QPoint& position)
{
    if (!m_gameLogic) {
        qDebug() << "GameBoard: нет gameLogic!";
        return false;
    }

    qDebug() << "GameBoard: размещение корабля";
    qDebug() << "  Размер:" << size;
    qDebug() << "  Ориентация:" << (orientation == 0 ? "Горизонтально" : "Вертикально");
    qDebug() << "  Позиция:" << position;

    Ship ship(size, static_cast<Ship::Orientation>(orientation), position);
    bool success = m_gameLogic->placeShip(m_player, ship);

    qDebug() << "  Результат:" << (success ? "УСПЕХ" : "НЕУДАЧА");

    update();
    emit shipPlaced(success, position);
    return success;
}

void GameBoard::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    if (!m_gameLogic) return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(240, 240, 240));

    drawGrid(painter);
    drawShots(painter);
    if (m_showShips) {
        drawShips(painter);
    }
}

void GameBoard::drawGrid(QPainter& painter)
{
    painter.setPen(QPen(Qt::gray, 1));
    for (int i = 0; i <= GRID_SIZE; ++i) {
        painter.drawLine(i * CELL_SIZE, 0, i * CELL_SIZE, GRID_SIZE * CELL_SIZE);
        painter.drawLine(0, i * CELL_SIZE, GRID_SIZE * CELL_SIZE, i * CELL_SIZE);
    }
}

void GameBoard::drawShips(QPainter& painter)
{
    painter.setBrush(QBrush(QColor(100, 100, 200)));
    painter.setPen(QPen(Qt::darkBlue, 2));

    for (int x = 0; x < GRID_SIZE; ++x) {
        for (int y = 0; y < GRID_SIZE; ++y) {
            QPoint cell(x, y);
            if (m_gameLogic->cellState(m_player, cell) == GameLogic::ShipCell) {
                painter.drawRect(cellRect(cell));
            }
        }
    }
}

void GameBoard::drawShots(QPainter& painter)
{
    for (int x = 0; x < GRID_SIZE; ++x) {
        for (int y = 0; y < GRID_SIZE; ++y) {
            QPoint cell(x, y);
            GameLogic::CellState state = m_gameLogic->cellState(m_player, cell);

            if (state == GameLogic::Hit) {
                painter.setBrush(Qt::red);
                painter.setPen(QPen(Qt::darkRed, 2));
                painter.drawEllipse(cellRect(cell).center(), CELL_SIZE/3, CELL_SIZE/3);
            } else if (state == GameLogic::Miss) {
                painter.setBrush(Qt::white);
                painter.setPen(QPen(Qt::black, 1));
                painter.drawEllipse(cellRect(cell).center(), CELL_SIZE/4, CELL_SIZE/4);
            }
        }
    }
}

QRect GameBoard::cellRect(const QPoint& cell) const
{
    return QRect(cell.x() * CELL_SIZE, cell.y() * CELL_SIZE, CELL_SIZE, CELL_SIZE);
}

QPoint GameBoard::cellAtPos(const QPoint& pos) const
{
    int x = pos.x() / CELL_SIZE;
    int y = pos.y() / CELL_SIZE;
    if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE)
        return QPoint(x, y);
    return QPoint(-1, -1);
}

void GameBoard::mousePressEvent(QMouseEvent* event)
{
    if (!m_interactive || !m_gameLogic) return;
    QPoint cell = cellAtPos(event->pos());
    if (cell.x() != -1 && cell.y() != -1) {
        emit cellClicked(cell);
    }
}
