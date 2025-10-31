#include <vector>
#include <iostream>
#include <stdexcept>
#include <queue>
#include <utility>

enum class Player {
    NONE,
    RED,    // Соединяет верх и низ (вертикально)
    BLUE    // Соединяет лево и право (горизонтально)
};

class HexBoard {
private:
    static const int SIZE = 11;
    std::vector<std::vector<Player>> board;

    // Правильные направления соседей в шестиугольной сетке
    const std::vector<std::pair<int, int>> neighbors = {
        {-1, 0}, {-1, 1},   // верхний, верхний-правый
        {0, -1}, {0, 1},    // левый, правый  
        {1, -1}, {1, 0}     // нижний-левый, нижний
    };

public:
    HexBoard() : board(SIZE, std::vector<Player>(SIZE, Player::NONE)) {}

    // Получить размер поля
    int getSize() const { return SIZE; }

    // Проверить валидность координат
    bool isValidPosition(int row, int col) const {
        return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
    }

    // Получить игрока в позиции
    Player getPlayer(int row, int col) const {
        if (!isValidPosition(row, col)) {
            throw std::out_of_range("Invalid board position");
        }
        return board[row][col];
    }

    // Сделать ход
    bool makeMove(int row, int col, Player player) {
        if (!isValidPosition(row, col)) {
            return false;
        }
        if (board[row][col] != Player::NONE) {
            return false; // Клетка уже занята
        }
        board[row][col] = player;
        return true;
    }

    // Получить список соседних клеток
    std::vector<std::pair<int, int>> getNeighbors(int row, int col) const {
        std::vector<std::pair<int, int>> result;

        for (const auto& dir : neighbors) {
            int newRow = row + dir.first;
            int newCol = col + dir.second;

            if (isValidPosition(newRow, newCol)) {
                result.emplace_back(newRow, newCol);
            }
        }

        return result;
    }

    // Проверить, является ли позиция стартовой границей для игрока
    bool isStartBorder(int row, int col, Player player) const {
        if (player == Player::BLUE) {
            return col == 0; // Левая граница для BLUE
        }
        else if (player == Player::RED) {
            return row == 0; // Верхняя граница для RED
        }
        return false;
    }

    // Проверить, является ли позиция конечной границей для игрока
    bool isEndBorder(int row, int col, Player player) const {
        if (player == Player::BLUE) {
            return col == SIZE - 1; // Правая граница для BLUE
        }
        else if (player == Player::RED) {
            return row == SIZE - 1; // Нижняя граница для RED
        }
        return false;
    }

    // Поиск в ширину для проверки соединения противоположных сторон
    bool hasPlayerWon(Player player) const {
        std::vector<std::vector<bool>> visited(SIZE, std::vector<bool>(SIZE, false));
        std::queue<std::pair<int, int>> q;

        // Добавляем все стартовые позиции на границе
        for (int i = 0; i < SIZE; ++i) {
            for (int j = 0; j < SIZE; ++j) {
                if (board[i][j] == player && isStartBorder(i, j, player)) {
                    q.push({ i, j });
                    visited[i][j] = true;
                }
            }
        }

        // BFS
        while (!q.empty()) {
            auto [row, col] = q.front();
            q.pop();

            // Если достигли противоположной границы - победа
            if (isEndBorder(row, col, player)) {
                return true;
            }

            // Проверяем всех соседей
            for (const auto& neighbor : getNeighbors(row, col)) {
                int newRow = neighbor.first;
                int newCol = neighbor.second;

                if (!visited[newRow][newCol] && board[newRow][newCol] == player) {
                    visited[newRow][newCol] = true;
                    q.push({ newRow, newCol });
                }
            }
        }

        return false;
    }

    // Проверить, закончена ли игра
    bool isGameOver() const {
        return hasPlayerWon(Player::RED) || hasPlayerWon(Player::BLUE);
    }

    // Получить победителя
    Player getWinner() const {
        if (hasPlayerWon(Player::RED)) return Player::RED;
        if (hasPlayerWon(Player::BLUE)) return Player::BLUE;
        return Player::NONE;
    }

    // Отобразить поле (простая текстовая визуализация)
    void display() const {
        std::cout << "Hex Board " << SIZE << "x" << SIZE << ":\n";
        std::cout << "RED connects TOP-BOTTOM, BLUE connects LEFT-RIGHT\n";

        for (int i = 0; i < SIZE; ++i) {
            // Отступ для создания "шестиугольного" вида
            for (int s = 0; s < i; ++s) {
                std::cout << " ";
            }

            for (int j = 0; j < SIZE; ++j) {
                char symbol = '.';
                if (board[i][j] == Player::RED) symbol = 'R';
                else if (board[i][j] == Player::BLUE) symbol = 'B';

                std::cout << symbol << " ";
            }
            std::cout << "\n";
        }
    }

    // Очистить поле
    void clear() {
        for (auto& row : board) {
            std::fill(row.begin(), row.end(), Player::NONE);
        }
    }
};

// Пример использования с демонстрацией проверки победы
int main() {
    HexBoard board;

    // Демонстрация: создаем выигрышный путь для RED (вертикально)
    for (int i = 0; i < 11; ++i) {
        board.makeMove(7, i, Player::BLUE);
    }

    board.display();

    // Проверка победы
    if (board.hasPlayerWon(Player::RED)) {
        std::cout << "\nRED player wins!\n";
    }
    if (board.hasPlayerWon(Player::BLUE)) {
        std::cout << "\nBLUE player wins!\n";
    }

    std::cout << "Game over: " << (board.isGameOver() ? "Yes" : "No") << "\n";
    std::cout << "Winner: " << (board.getWinner() == Player::RED ? "RED" :
        (board.getWinner() == Player::BLUE ? "BLUE" : "NONE")) << "\n";

    return 0;
}