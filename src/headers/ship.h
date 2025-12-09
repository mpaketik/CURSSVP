#ifndef SHIP_H
#define SHIP_H

#include <QVector>
#include <QPoint>

class Ship
{
public:
    enum Orientation { Horizontal, Vertical };

    Ship(int size, Orientation orientation, QPoint position);

    int size() const { return m_size; }
    Orientation orientation() const { return m_orientation; }
    QPoint position() const { return m_position; }
    QVector<QPoint> cells() const;
    bool isDestroyed() const;
    bool hit(const QPoint& cell);
    bool contains(const QPoint& cell) const;

private:
    int m_size;
    Orientation m_orientation;
    QPoint m_position;
    QVector<bool> m_hits;
};

#endif // SHIP_H
