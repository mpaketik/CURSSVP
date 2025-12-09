#include "ship.h"

Ship::Ship(int size, Orientation orientation, QPoint position)
    : m_size(size), m_orientation(orientation), m_position(position)
{
    m_hits.resize(size);
    std::fill(m_hits.begin(), m_hits.end(), false);
}

QVector<QPoint> Ship::cells() const
{
    QVector<QPoint> result;
    for (int i = 0; i < m_size; ++i) {
        if (m_orientation == Horizontal) {
            result.append(QPoint(m_position.x() + i, m_position.y()));
        } else {
            result.append(QPoint(m_position.x(), m_position.y() + i));
        }
    }
    return result;
}

bool Ship::isDestroyed() const
{
    for (bool hit : m_hits) {
        if (!hit) return false;
    }
    return true;
}

bool Ship::hit(const QPoint& cell)
{
    QVector<QPoint> shipCells = cells();
    for (int i = 0; i < shipCells.size(); ++i) {
        if (shipCells[i] == cell) {
            m_hits[i] = true;
            return true;
        }
    }
    return false;
}

bool Ship::contains(const QPoint& cell) const
{
    return cells().contains(cell);
}
