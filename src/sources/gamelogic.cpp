#include "gamelogic.h"
#include <QDebug>

GameLogic::GameLogic() : m_gameState(Placement)
{
}

bool GameLogic::placeShip(int player, const Ship& ship)
{
    if (m_gameState != Placement) {
        qDebug() << "Нельзя разместить корабль: игра не в режиме расстановки";
        return false;
    }

    QVector<Ship>& ships = (player == 1) ? m_player1Ships : m_player2Ships;

    if (ships.size() >= 10) {
        qDebug() << "Нельзя разместить корабль: у игрока уже 10 кораблей";
        return false;
    }

    if (!isValidShipPosition(player, ship)) {
        qDebug() << "Неверная позиция корабля для игрока" << player;
        return false;
    }

    ships.append(ship);
    qDebug() << "✓ Корабль размещен для игрока" << player
             << "размер:" << ship.size()
             << "позиция:" << ship.position()
             << "ориентация:" << (ship.orientation() == Ship::Horizontal ? "Горизонтально" : "Вертикально")
             << "всего кораблей:" << ships.size();

    return true;
}

bool GameLogic::makeMove(int player, const QPoint& cell)
{
    qDebug() << "Ход игрока" << player << "в клетку" << cell << "состояние игры:" << m_gameState;

    if ((player == 1 && m_gameState != Player1Turn) ||
        (player == 2 && m_gameState != Player2Turn)) {
        qDebug() << "Не очередь игрока";
        return false;
    }

    QVector<QPoint>& shots = (player == 1) ? m_player1Shots : m_player2Shots;
    QVector<Ship>& enemyShips = (player == 1) ? m_player2Ships : m_player1Ships;

    if (shots.contains(cell)) {
        qDebug() << "Уже стреляли сюда";
        return false;
    }

    shots.append(cell);

    // Проверяем попадание
    for (Ship& ship : enemyShips) {
        if (ship.hit(cell)) {
            qDebug() << "ПОПАДАНИЕ! Корабль уничтожен:" << ship.isDestroyed();

            if (ship.isDestroyed()) {
                qDebug() << "Корабль уничтожен! Отмечаем область вокруг.";
                markAreaAroundShip(player, ship);
            }

            if (allShipsDestroyed(player == 1 ? 2 : 1)) {
                m_gameState = GameOver;
                qDebug() << "ИГРА ОКОНЧЕНА! Победитель: игрок" << player;
            }
            return true;
        }
    }

    // Смена хода
    m_gameState = (m_gameState == Player1Turn) ? Player2Turn : Player1Turn;
    qDebug() << "МИМО. Следующий игрок:" << (m_gameState == Player1Turn ? 1 : 2);
    return false;
}

GameLogic::CellState GameLogic::cellState(int player, const QPoint& cell) const
{
    const QVector<Ship>& ownShips = (player == 1) ? m_player1Ships : m_player2Ships;
    const QVector<QPoint>& enemyShots = (player == 1) ? m_player2Shots : m_player1Shots;

    if (enemyShots.contains(cell)) {
        for (const Ship& ship : ownShips) {
            if (ship.contains(cell)) {
                return Hit;
            }
        }
        return Miss;
    }

    for (const Ship& ship : ownShips) {
        if (ship.contains(cell)) {
            return ShipCell;
        }
    }

    return Empty;
}

int GameLogic::currentPlayer() const
{
    return (m_gameState == Player1Turn) ? 1 : 2;
}

int GameLogic::getWinner() const
{
    if (m_gameState != GameOver) return 0;
    return allShipsDestroyed(1) ? 2 : 1;
}

void GameLogic::startGame()
{
    if (m_player1Ships.size() == 10 && m_player2Ships.size() == 10) {
        m_gameState = Player1Turn;
        qDebug() << "Игра начата вручную";
    } else {
        qDebug() << "Нельзя начать игру. Кораблей у игрока 1:" << m_player1Ships.size()
                 << "Кораблей у игрока 2:" << m_player2Ships.size();
    }
}

void GameLogic::reset()
{
    m_player1Ships.clear();
    m_player2Ships.clear();
    m_player1Shots.clear();
    m_player2Shots.clear();
    m_gameState = Placement;
    qDebug() << "Игра сброшена";
}

bool GameLogic::isValidShipPosition(int player, const Ship& ship) const
{
    const QVector<Ship>& ships = (player == 1) ? m_player1Ships : m_player2Ships;
    QVector<QPoint> newCells = ship.cells();

    qDebug() << "Проверка позиции корабля размером" << ship.size();

    // 1. Проверка границ
    for (const QPoint& cell : newCells) {
        if (cell.x() < 0 || cell.x() >= 10 || cell.y() < 0 || cell.y() >= 10) {
            qDebug() << "  ✗ Выход за границы:" << cell;
            return false;
        }
    }

    // 2. Проверка пересечения с существующими кораблями
    for (const Ship& existingShip : ships) {
        QVector<QPoint> existingCells = existingShip.cells();
        for (const QPoint& existingCell : existingCells) {
            for (const QPoint& newCell : newCells) {
                // Проверяем соседние клетки (включая диагонали)
                // Корабли не должны касаться друг друга
                int dx = qAbs(existingCell.x() - newCell.x());
                int dy = qAbs(existingCell.y() - newCell.y());

                if (dx <= 1 && dy <= 1) {
                    qDebug() << "  ✗ Касание другого корабля в" << newCell;
                    return false;
                }
            }
        }
    }

    qDebug() << "  ✓ Позиция допустима";
    return true;
}

bool GameLogic::allShipsDestroyed(int player) const
{
    const QVector<Ship>& ships = (player == 1) ? m_player1Ships : m_player2Ships;
    for (const Ship& ship : ships) {
        if (!ship.isDestroyed()) return false;
    }
    return true;
}

void GameLogic::markAreaAroundShip(int player, const Ship& ship)
{
    QVector<QPoint>& shots = (player == 1) ? m_player1Shots : m_player2Shots;
    QVector<QPoint> area = getAreaAroundShip(ship);

    for (const QPoint& cell : area) {
        if (!shots.contains(cell)) {
            shots.append(cell);
            qDebug() << "Отмечена область вокруг корабля:" << cell;
        }
    }
}

QVector<QPoint> GameLogic::getAreaAroundShip(const Ship& ship) const
{
    QVector<QPoint> area;
    QVector<QPoint> shipCells = ship.cells();

    for (const QPoint& cell : shipCells) {
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                QPoint neighbor(cell.x() + dx, cell.y() + dy);

                if (neighbor.x() >= 0 && neighbor.x() < 10 &&
                    neighbor.y() >= 0 && neighbor.y() < 10) {

                    if (!shipCells.contains(neighbor)) {
                        if (!area.contains(neighbor)) {
                            area.append(neighbor);
                        }
                    }
                }
            }
        }
    }

    return area;
}
