#include <QtTest>
#include "../../src/headers/ship.h"

class TestShip : public QObject
{
    Q_OBJECT

private slots:
    void testShipCreation();
    void testShipHit();
};

void TestShip::testShipCreation()
{
    Ship ship(2, Ship::Horizontal, QPoint(1, 1));
    QCOMPARE(ship.size(), 2);
    QCOMPARE(ship.orientation(), Ship::Horizontal);
    QVERIFY(!ship.isDestroyed());
}

void TestShip::testShipHit()
{
    Ship ship(1, Ship::Horizontal, QPoint(1, 1));
    QVERIFY(ship.hit(QPoint(1, 1)));
    QVERIFY(ship.isDestroyed());
}

QTEST_APPLESS_MAIN(TestShip)
#include "TestShip.moc"
