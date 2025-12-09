#include <QtTest>
#include "../../src/headers/gamelogic.h"

class TestGameLogic : public QObject
{
    Q_OBJECT

private slots:
    void testInitialState();
    void testPlaceSmallShip();
};


void TestGameLogic::testInitialState()
{
    GameLogic logic;
    QCOMPARE(logic.gameState(), GameLogic::Placement);
    QCOMPARE(logic.shipsCount(1), 0);
    QCOMPARE(logic.shipsCount(2), 0);
}

void TestGameLogic::testPlaceSmallShip()
{
    GameLogic logic;
    Ship ship(1, Ship::Horizontal, QPoint(0, 0));

    QVERIFY(logic.placeShip(1, ship));
    QCOMPARE(logic.shipsCount(1), 1);
}

QTEST_APPLESS_MAIN(TestGameLogic)
#include "TestGameLogic.moc"
