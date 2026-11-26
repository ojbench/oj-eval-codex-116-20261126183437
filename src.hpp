#ifndef SRC_HPP
#define SRC_HPP

#include <deque>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Map;
enum class instruction { UP, DOWN, LEFT, RIGHT, NONE };

bool is_food(Map* map, int x, int y);
bool is_wall(Map* map, int x, int y);
void eat_food(Map* map, int x, int y);
int get_height(Map* map);
int get_width(Map* map);

inline instruction parse_instruction(char ch) {
    switch (ch) {
        case 'U': return instruction::UP;
        case 'D': return instruction::DOWN;
        case 'L': return instruction::LEFT;
        case 'R': return instruction::RIGHT;
        default: return instruction::NONE;
    }
}

struct Snake {
    std::deque<std::pair<int, int>> body;
    instruction direction = instruction::NONE;

    void initialize(int x, int y, instruction ins) {
        body.clear();
        body.emplace_back(x, y);
        direction = ins;
    }

    int get_length() { return static_cast<int>(body.size()); }

    bool move(Map* map, instruction ins) {
        if (ins == instruction::NONE) ins = direction;
        if ((direction == instruction::UP && ins == instruction::DOWN) ||
            (direction == instruction::DOWN && ins == instruction::UP) ||
            (direction == instruction::LEFT && ins == instruction::RIGHT) ||
            (direction == instruction::RIGHT && ins == instruction::LEFT)) {
            return false;
        }
        auto head = body.front();
        switch (ins) {
            case instruction::UP: --head.first; break;
            case instruction::DOWN: ++head.first; break;
            case instruction::LEFT: --head.second; break;
            case instruction::RIGHT: ++head.second; break;
            default: return false;
        }
        if (head.first < 0 || head.first >= get_height(map) ||
            head.second < 0 || head.second >= get_width(map) ||
            is_wall(map, head.first, head.second)) return false;
        const bool grows = is_food(map, head.first, head.second);
        // A non-growing move vacates the old tail at the same time.
        const int occupied = get_length() - (grows ? 0 : 1);
        for (int i = 0; i < occupied; ++i) {
            if (body[i] == head) return false;
        }

        // Commit the move only after all collision checks pass.
        body.push_front(head);
        if (grows) eat_food(map, head.first, head.second);
        else body.pop_back();
        direction = ins;
        return true;
    }

    std::pair<int, std::pair<int, int>*> get_snake() {
        auto* cells = new std::pair<int, int>[body.size()];
        for (int i = 0; i < get_length(); ++i) cells[i] = body[i];
        return {get_length(), cells};
    }
};

const int MaxWidth = 20;
struct Map {
    bool wall[MaxWidth][MaxWidth] = {};
    bool food[MaxWidth][MaxWidth] = {};
    int width = 0, height = 0;

    int get_height() { return height; }
    int get_width() { return width; }
    bool is_food(int x, int y) { return food[x][y]; }
    void eat_food(int x, int y) { food[x][y] = false; }
    bool is_wall(int x, int y) { return wall[x][y]; }

    void initialize(Snake* snake) {
        std::cin >> height >> width;
        int head_x = -1, head_y = -1;
        for (int x = 0; x < height; ++x) {
            std::string row;
            std::cin >> row;
            for (int y = 0; y < width; ++y) {
                wall[x][y] = row[y] == '#';
                food[x][y] = row[y] == '*';
                if (row[y] == '@') {
                    head_x = x;
                    head_y = y;
                }
            }
        }
        char direction;
        std::cin >> direction;
        snake->initialize(head_x, head_y, parse_instruction(direction));
    }

    void print(Snake* snake) {
        std::vector<std::string> rows(height, std::string(width, '.'));
        for (int x = 0; x < height; ++x) {
            for (int y = 0; y < width; ++y) {
                if (wall[x][y]) rows[x][y] = '#';
                else if (food[x][y]) rows[x][y] = '*';
            }
        }
        auto cells = snake->get_snake();
        for (int i = 0; i < cells.first; ++i) {
            rows[cells.second[i].first][cells.second[i].second] = i == 0 ? '@' : 'o';
        }
        delete[] cells.second;
        for (const auto& row : rows) std::cout << row << '\n';
    }
};

struct Game {
    Map* map = nullptr;
    Snake* snake = nullptr;
    int score = 0, round = 0;

    ~Game() {
        delete map;
        delete snake;
    }

    void initialize() {
        delete map;
        delete snake;
        map = new Map();
        snake = new Snake();
        map->initialize(snake);
        score = round = 0;
    }

    bool step() {
        std::string command;
        if (!(std::cin >> command)) return false;
        if (!snake->move(map, parse_instruction(command[0]))) return false;
        ++score;
        return true;
    }

    void print() {
        std::cout << "Round: " << round << '\n';
        map->print(snake);
    }

    void play() {
        while (step()) {
            ++round;
            print();
        }
        score += snake->get_length();
        std::cout << "Game Over\nScore: " << score << '\n';
    }
};

#endif
