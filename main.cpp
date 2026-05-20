#include <array>
#include <cctype>
#include <iostream>
#include <random>
#include <string>
#include <vector>

void clearScreen() {
    for (int i = 0; i < 40; i++) {
        std::cout << '\n';
    }
}

template <typename T>
struct Position {
    T row;
    T col;
};

template <int Rows, int Cols, int TotalLevels>
class MazeGame {
public:
    MazeGame() {
        static_assert(Rows >= 5 && Cols >= 5, "Maze must be at least 5x5.");
        static_assert(Rows % 2 == 1 && Cols % 2 == 1,
                      "Rows and Cols should be odd for random mazes.");
        static_assert(TotalLevels >= 1, "There must be at least one level.");
        generateRandomMaze();
    }

    int steps() const {
        return steps_;
    }

    int level() const {
        return level_;
    }

    int totalLevels() const {
        return TotalLevels;
    }

    void print() const {
        std::cout << "Level: " << level_ << "/" << TotalLevels
                  << "  Steps: " << steps_ << '\n';
        if (!message_.empty()) {
            std::cout << message_ << '\n';
        }

        for (const std::string& row : maze_) {
            std::cout << row << '\n';
        }
    }

    bool move(char input) {
        Position<int> next = player_;
        input = static_cast<char>(std::tolower(static_cast<unsigned char>(input)));

        if (input == 'w') {
            next.row--;
        } else if (input == 's') {
            next.row++;
        } else if (input == 'a') {
            next.col--;
        } else if (input == 'd') {
            next.col++;
        } else {
            message_ = "Use W/A/S/D to move, or Q to quit.";
            return false;
        }

        if (!isInside(next)) {
            message_ = "You cannot leave the map.";
            return false;
        }

        const char target = maze_[next.row][next.col];
        if (target == '#') {
            message_ = "You hit a wall.";
            return false;
        }

        steps_++;
        message_.clear();

        if (target == 'E') {
            finishLevel();
            return true;
        }

        maze_[player_.row][player_.col] = ' ';
        player_ = next;
        maze_[player_.row][player_.col] = 'P';
        return false;
    }

    bool won() const {
        return won_;
    }

private:
    std::array<std::string, Rows> maze_{};
    Position<int> player_{1, 1};
    bool won_ = false;
    int level_ = 1;
    int steps_ = 0;
    std::string message_;
    std::mt19937 rng_{std::random_device{}()};

    void finishLevel() {
        if (level_ == TotalLevels) {
            won_ = true;
            return;
        }

        level_++;
        generateRandomMaze();
        message_ = "Level cleared. Welcome to the next maze.";
    }

    void generateRandomMaze() {
        for (std::string& row : maze_) {
            row = std::string(Cols, '#');
        }

        player_ = {1, 1};
        maze_[player_.row][player_.col] = ' ';

        std::vector<Position<int>> stack;
        stack.push_back(player_);

        while (!stack.empty()) {
            Position<int> current = stack.back();
            std::vector<Position<int>> unvisited = unvisitedNeighbors(current);

            if (unvisited.empty()) {
                stack.pop_back();
            } else {
                std::uniform_int_distribution<int> dist(
                    0, static_cast<int>(unvisited.size()) - 1);
                Position<int> next = unvisited[dist(rng_)];

                int wallRow = (current.row + next.row) / 2;
                int wallCol = (current.col + next.col) / 2;
                maze_[wallRow][wallCol] = ' ';
                maze_[next.row][next.col] = ' ';

                stack.push_back(next);
            }
        }

        maze_[1][1] = 'P';
        maze_[Rows - 2][Cols - 2] = 'E';
    }

    std::vector<Position<int>> unvisitedNeighbors(Position<int> position) const {
        std::vector<Position<int>> neighbors;
        std::array<Position<int>, 4> directions = {
            Position<int>{-2, 0},
            Position<int>{2, 0},
            Position<int>{0, -2},
            Position<int>{0, 2},
        };

        for (Position<int> dir : directions) {
            Position<int> next = {position.row + dir.row, position.col + dir.col};
            if (isInside(next) && maze_[next.row][next.col] == '#') {
                neighbors.push_back(next);
            }
        }

        return neighbors;
    }

    bool isInside(Position<int> position) const {
        return position.row > 0 && position.row < Rows - 1 &&
               position.col > 0 && position.col < Cols - 1;
    }
};

template <typename Game>
void runGame(Game& game) {
    while (!game.won()) {
        clearScreen();
        game.print();

        std::cout << "Move with W/A/S/D, Q to quit: ";
        char input;
        if (!(std::cin >> input)) {
            std::cout << "Input ended.\n";
            return;
        }

        if (input == 'q' || input == 'Q') {
            std::cout << "Goodbye.\n";
            return;
        }

        game.move(input);
        std::cout << '\n';
    }

    std::cout << "You cleared all " << game.totalLevels()
              << " levels in " << game.steps() << " steps!\n";
}

int main() {
    MazeGame<11, 21, 3> game;
    runGame(game);
}
