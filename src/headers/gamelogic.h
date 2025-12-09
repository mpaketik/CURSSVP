#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include "ship.h"
#include <QVector>
#include <QPoint>
#include <algorithm>

class GameLogic
{
public:
    enum CellState { Empty, ShipCell, Hit, Miss };
    enum GameState { Placement, Player1Turn, Player2Turn, GameOver };

    GameLogic();

    bool placeShip(int player, const Ship& ship);
    bool makeMove(int player, const QPoint& cell);
    CellState cellState(int player, const QPoint& cell) const;
    GameState gameState() const { return m_gameState; }
    int currentPlayer() const;
    int getWinner() const;
    void startGame();
    void reset();
    int shipsCount(int player) const { return (player == 1) ? m_player1Ships.size() : m_player2Ships.size(); }

private:
    bool isValidShipPosition(int player, const Ship& ship) const;
    bool allShipsDestroyed(int player) const;
    void markAreaAroundShip(int player, const Ship& ship);
    QVector<QPoint> getAreaAroundShip(const Ship& ship) const;

    QVector<Ship> m_player1Ships;
    QVector<Ship> m_player2Ships;
    QVector<QPoint> m_player1Shots;
    QVector<QPoint> m_player2Shots;
    GameState m_gameState;
};

#endif // GAMELOGIC_H
