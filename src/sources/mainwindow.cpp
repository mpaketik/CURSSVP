#include "headers/mainwindow.h"
#include "ui_mainwindow.h"
#include "headers/gamelogic.h"
#include "headers/gameboard.h"
#include "headers/ship.h"
#include <QMessageBox>
#include <QDebug>
#include <QRandomGenerator>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_gameLogic(new GameLogic())
    , m_playerBoard(nullptr)
    , m_enemyBoard(nullptr)
    , m_aiTimer(new QTimer(this))
    , m_currentShipIndex(0)
    , m_currentOrientation(0)
    , m_isPlacing(true)
{
    ui->setupUi(this);

    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::onStartGameClicked);
    connect(ui->resetButton, &QPushButton::clicked, this, &MainWindow::onResetGameClicked);
    connect(ui->autoPlaceButton, &QPushButton::clicked, this, &MainWindow::onAutoPlaceClicked);
    connect(ui->horizontalRadio, &QRadioButton::toggled, this, &MainWindow::onOrientationChanged);
    connect(m_aiTimer, &QTimer::timeout, this, &MainWindow::onAITurn);

    // Правильный набор кораблей для морского боя:
    // 1 корабль на 4 клетки
    // 2 корабля на 3 клетки
    // 3 корабля на 2 клетки
    // 4 корабля на 1 клетку
    m_shipsToPlace = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};

    qDebug() << "=== ИНИЦИАЛИЗАЦИЯ ===";
    qDebug() << "Порядок расстановки кораблей:";
    for (int i = 0; i < m_shipsToPlace.size(); ++i) {
        qDebug() << i << "-> размер:" << m_shipsToPlace[i];
    }

    setupGame();
}

void MainWindow::setupGame()
{
    // Удаляем старые доски если есть
    if (m_playerBoard) {
        delete m_playerBoard;
        m_playerBoard = nullptr;
    }
    if (m_enemyBoard) {
        delete m_enemyBoard;
        m_enemyBoard = nullptr;
    }

    m_gameLogic->reset();

    // Создаем новые доски
    m_playerBoard = new GameBoard(ui->playerGroupBox, 1);
    m_enemyBoard = new GameBoard(ui->enemyGroupBox, 2);

    m_playerBoard->setParent(ui->playerGroupBox);
    m_enemyBoard->setParent(ui->enemyGroupBox);
    m_playerBoard->setGeometry(10, 20, 300, 300);
    m_enemyBoard->setGeometry(10, 20, 300, 300);

    m_playerBoard->setGameLogic(m_gameLogic);
    m_enemyBoard->setGameLogic(m_gameLogic);

    m_playerBoard->setShowShips(true);
    m_enemyBoard->setShowShips(false);

    m_playerBoard->setInteractive(true);
    m_enemyBoard->setInteractive(false);

    // Подключаем сигналы
    connect(m_playerBoard, &GameBoard::cellClicked, this, &MainWindow::onPlayerBoardClicked);
    connect(m_playerBoard, &GameBoard::shipPlaced, this, &MainWindow::onPlayerShipPlaced);
    connect(m_enemyBoard, &GameBoard::cellClicked, this, &MainWindow::onEnemyBoardClicked);

    m_aiTimer->start(1000);

    m_currentShipIndex = 0;
    m_currentOrientation = 0;
    m_isPlacing = true;
    ui->horizontalRadio->setChecked(true);
    ui->startButton->setEnabled(false);

    updateStatus();
    updateShipPlacementUI();

    m_playerBoard->show(); // Убеждаемся, что новые виджеты показаны
    m_enemyBoard->show(); // Убеждаемся, что новые виджеты показаны
    ui->playerGroupBox->update(); // Принудительно обновляем родительский контейнер
    ui->enemyGroupBox->update();
}

MainWindow::~MainWindow()
{
    delete m_gameLogic;
    delete m_playerBoard;
    delete m_enemyBoard;
    delete ui;
}

void MainWindow::onPlayerBoardClicked(const QPoint& cell)
{
    if (!m_isPlacing) return;

    if (m_currentShipIndex < m_shipsToPlace.size()) {
        int shipSize = m_shipsToPlace[m_currentShipIndex];

        qDebug() << "\n=== КЛИК ПО ПОЛЮ ===";
        qDebug() << "Текущий корабль:" << m_currentShipIndex << "/" << m_shipsToPlace.size();
        qDebug() << "Размер корабля:" << shipSize;
        qDebug() << "Клетка:" << cell;
        qDebug() << "Ориентация:" << (m_currentOrientation == 0 ? "Горизонтально" : "Вертикально");

        m_playerBoard->tryPlaceShip(shipSize, m_currentOrientation, cell);
    } else {
        qDebug() << "Все корабли уже расставлены!";
    }
}

void MainWindow::onPlayerShipPlaced(bool success, const QPoint& position)
{
    qDebug() << "Корабль размещен:" << (success ? "УСПЕШНО" : "НЕУДАЧНО")
             << "в позиции:" << position;

    if (!success) {
        QMessageBox::warning(this, "Ошибка",
            QString("Невозможно разместить корабль размером %1 здесь!\n\n"
                   "Причины:\n"
                   "1. Выход за границы поля\n"
                   "2. Касание другого корабля\n"
                   "3. Пересечение с другим кораблем")
            .arg(m_shipsToPlace[m_currentShipIndex]));
        return;
    }

    if (m_currentShipIndex < m_shipsToPlace.size()) {
        m_currentShipIndex++;
        qDebug() << "Переходим к следующему кораблю. Новый индекс:" << m_currentShipIndex;
        updateShipPlacementUI();

        if (m_currentShipIndex == m_shipsToPlace.size()) {
            // Все корабли расставлены
            m_isPlacing = false;
            m_playerBoard->setInteractive(false);
            autoPlaceShips(2);
            ui->startButton->setEnabled(true);
            qDebug() << "=== ВСЕ КОРАБЛИ РАССТАВЛЕНЫ! ===";
        }
    }
}

void MainWindow::onEnemyBoardClicked(const QPoint& cell)
{
    if (m_gameLogic->gameState() != GameLogic::Player1Turn) {
        return;
    }

    bool hit = m_gameLogic->makeMove(1, cell);
    qDebug() << "Выстрел по врагу:" << cell << "-" << (hit ? "ПОПАДАНИЕ!" : "МИМО");

    m_playerBoard->update();
    m_enemyBoard->update();
    updateStatus();

    if (m_gameLogic->gameState() == GameLogic::GameOver) {
        int winner = m_gameLogic->getWinner();
        QMessageBox::information(this, "Конец игры", QString("Игрок %1 победил!").arg(winner));
        m_enemyBoard->setInteractive(false);
    }
}

void MainWindow::onStartGameClicked()
{
    qDebug() << "=== НАЧАЛО ИГРЫ ===";
    qDebug() << "Кораблей у игрока 1:" << m_gameLogic->shipsCount(1);
    qDebug() << "Кораблей у игрока 2:" << m_gameLogic->shipsCount(2);

    if (m_gameLogic->shipsCount(1) != 10 || m_gameLogic->shipsCount(2) != 10) {
        QMessageBox::warning(this, "Ошибка",
            QString("Не все корабли расставлены!\n"
                   "Игрок 1: %1/10\n"
                   "Игрок 2: %2/10")
            .arg(m_gameLogic->shipsCount(1))
            .arg(m_gameLogic->shipsCount(2)));
        return;
    }

    m_gameLogic->startGame();
    m_enemyBoard->setInteractive(true);
    updateStatus();
    qDebug() << "Игра начата! Ваш ход.";
}

void MainWindow::onResetGameClicked()
{
    qDebug() << "=== НОВАЯ ИГРА ===";
    setupGame();
}

void MainWindow::onAITurn()
{
    if (m_gameLogic->gameState() != GameLogic::Player2Turn)
        return;

    qDebug() << "=== ХОД ИИ ===";

    QPoint target;
    int attempts = 0;
    do {
        int x = QRandomGenerator::global()->bounded(10);
        int y = QRandomGenerator::global()->bounded(10);
        target = QPoint(x, y);
        attempts++;
        if (attempts > 50) break;
    } while (m_gameLogic->cellState(1, target) == GameLogic::Hit ||
             m_gameLogic->cellState(1, target) == GameLogic::Miss);

    qDebug() << "ИИ стреляет в:" << target;
    bool hit = m_gameLogic->makeMove(2, target);
    qDebug() << "Результат:" << (hit ? "ПОПАДАНИЕ!" : "МИМО");

    m_playerBoard->update();
    m_enemyBoard->update();
    updateStatus();

    if (m_gameLogic->gameState() == GameLogic::GameOver) {
        int winner = m_gameLogic->getWinner();
        qDebug() << "ИГРА ОКОНЧЕНА! Победитель: игрок" << winner;
        QMessageBox::information(this, "Конец игры", QString("Игрок %1 победил!").arg(winner));
    }
}

void MainWindow::onAutoPlaceClicked()
{
    qDebug() << "=== АВТОРАССТАНОВКА ===";
    m_gameLogic->reset();
    autoPlaceShips(1);
    autoPlaceShips(2);
    m_isPlacing = false;
    m_playerBoard->setInteractive(false);
    updateShipPlacementUI();
    ui->startButton->setEnabled(true);
    QMessageBox::information(this, "Авторасстановка", "Корабли расставлены автоматически!");
}

void MainWindow::onOrientationChanged(bool horizontal)
{
    m_currentOrientation = horizontal ? 0 : 1;  // 0 = Horizontal, 1 = Vertical
    qDebug() << "Ориентация изменена:" << (horizontal ? "Горизонтально" : "Вертикально");
}

void MainWindow::updateStatus()
{
    QString status;
    switch (m_gameLogic->gameState()) {
    case GameLogic::Placement:
        status = "Расстановка кораблей";
        break;
    case GameLogic::Player1Turn:
        status = "Ваш ход - стреляйте по правому полю!";
        break;
    case GameLogic::Player2Turn:
        status = "Ход противника...";
        break;
    case GameLogic::GameOver:
        status = "Игра окончена!";
        break;
    }
    ui->statusLabel->setText(status);
}

bool MainWindow::tryPlaceShip(int player, int size, int orientation, const QPoint& position)
{
    Ship::Orientation orient = static_cast<Ship::Orientation>(orientation);
    Ship ship(size, orient, position);
    bool result = m_gameLogic->placeShip(player, ship);

    qDebug() << "Попытка разместить корабль:";
    qDebug() << "  Игрок:" << player;
    qDebug() << "  Размер:" << size;
    qDebug() << "  Ориентация:" << (orient == Ship::Horizontal ? "Горизонтально" : "Вертикально");
    qDebug() << "  Позиция:" << position;
    qDebug() << "  Результат:" << (result ? "УСПЕХ" : "НЕУДАЧА");

    return result;
}

void MainWindow::autoPlaceShips(int player)
{
    QVector<int> shipSizes = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};

    int placed = 0;
    for (int size : shipSizes) {
        bool shipPlaced = false;
        int attempts = 0;

        qDebug() << "Авторасстановка: корабль размером" << size << "для игрока" << player;

        while (!shipPlaced && attempts < 100) {
            int orient = QRandomGenerator::global()->bounded(2);
            Ship::Orientation orientation = static_cast<Ship::Orientation>(orient);

            // Правильный расчет границ
            int maxX = (orientation == Ship::Horizontal) ? 10 - size : 9;
            int maxY = (orientation == Ship::Vertical) ? 10 - size : 9;

            if (maxX < 0) maxX = 0;
            if (maxY < 0) maxY = 0;

            int x = QRandomGenerator::global()->bounded(maxX + 1);
            int y = QRandomGenerator::global()->bounded(maxY + 1);

            QPoint pos(x, y);

            if (tryPlaceShip(player, size, orient, pos)) {
                placed++;
                shipPlaced = true;
                qDebug() << "✓ Успешно размещен корабль размером" << size << "в" << pos;
            }
            attempts++;
        }

        if (!shipPlaced) {
            qDebug() << "✗ Не удалось разместить корабль размером" << size;
        }
    }

    qDebug() << "Игрок" << player << "разместил" << placed << "/10 кораблей";
}

void MainWindow::updateShipPlacementUI()
{
    if (m_isPlacing && m_currentShipIndex < m_shipsToPlace.size()) {
        int shipSize = m_shipsToPlace[m_currentShipIndex];
        int remaining = m_shipsToPlace.size() - m_currentShipIndex;
        ui->shipInfoLabel->setText(
            QString("<b>Расстановка кораблей</b><br>"
                   "Текущий корабль: <font color='blue'>%1 клетки</font><br>"
                   "Осталось расставить: <font color='red'>%2 кораблей</font>")
            .arg(shipSize)
            .arg(remaining)
        );
    } else if (m_isPlacing) {
        ui->shipInfoLabel->setText("<b>Расстановка завершена!</b><br>Нажмите 'Начать игру'");
    } else {
        ui->shipInfoLabel->setText("<b>Готово к игре!</b><br>Нажмите 'Начать игру'");
    }
}
