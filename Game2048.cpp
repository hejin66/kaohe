#include <iostream>
#include <iomanip>
#include <cassert>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <algorithm>
#include <vector>

#ifdef _WIN32
#include <conio.h>
#endif

// 控制台清屏
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// 给不同数字上色（ANSI 256 色，VS Code 终端 / Windows Terminal 支持）
static const std::string RESET = "\033[0m";
static std::string tileColor(int v) {
    switch (v) {
        case 2:    return "\033[38;5;250m"; // 浅灰
        case 4:    return "\033[38;5;252m";
        case 8:    return "\033[38;5;214m"; // 橙
        case 16:   return "\033[38;5;215m";
        case 32:   return "\033[38;5;203m"; // 红
        case 64:   return "\033[38;5;196m";
        case 128:  return "\033[38;5;226m"; // 黄
        case 256:  return "\033[38;5;190m";
        case 512:  return "\033[38;5;46m";  // 绿
        case 1024: return "\033[38;5;21m";  // 蓝
        case 2048: return "\033[38;5;201m"; // 品红
        default:   return "\033[38;5;123m"; // 更大的数字
    }
}

// 读取一次按键：方向键 / WASD / U(撤销) / Q(退出)
char readKey() {
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224) {          // 方向键是两个字节
        int code = _getch();
        switch (code) {
            case 72: return 'w'; // 上
            case 80: return 's'; // 下
            case 75: return 'a'; // 左
            case 77: return 'd'; // 右
        }
        return 0;
    }
    return (char)ch;
#else
    char ch;
    std::cin >> ch;
    return ch;
#endif
}

// 2048 游戏棋盘（4x4，0 表示空格）
class Board {
public:
    Board() : score(0) {
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                grid[r][c] = 0;
    }

    // 测试用：设置某格
    void set(int r, int c, int v) { grid[r][c] = v; }
    // 测试用：读取某格
    int get(int r, int c) const { return grid[r][c]; }
    int getScore() const { return score; }

    // 四个方向的移动。返回该步是否真的改变了棋盘（用于判断是否为有效移动）
    bool moveLeft() {
        bool changed = false;
        for (int r = 0; r < 4; r++) {
            // 1. 压缩：非零数字往左挤，去掉中间的 0（读写指针法）
            int write = 0;
            for (int read = 0; read < 4; read++) {
                if (grid[r][read] != 0) {
                    if (write != read) {
                        grid[r][write] = grid[r][read];
                        grid[r][read] = 0;
                        changed = true;
                    }
                    write++;
                }
            }

            // 2. 合并：相邻两个相等就合并（左×2，右清零），每个方块一轮只合并一次
            for (int c = 0; c < 3; c++) {
                if (grid[r][c] != 0 && grid[r][c] == grid[r][c + 1]) {
                    grid[r][c] *= 2;
                    score += grid[r][c];
                    grid[r][c + 1] = 0;
                    changed = true;
                    c++; // 跳过刚合并的那一对
                }
            }

            // 3. 再压缩一次（合并后中间又出现了 0）
            write = 0;
            for (int read = 0; read < 4; read++) {
                if (grid[r][read] != 0) {
                    if (write != read) {
                        grid[r][write] = grid[r][read];
                        grid[r][read] = 0;
                        changed = true;
                    }
                    write++;
                }
            }
        }
        return changed;
    }

    bool moveRight() {
        reverseRows();
        bool changed = moveLeft();
        reverseRows();
        return changed;
    }

    bool moveUp() {
        transpose();
        bool changed = moveLeft();
        transpose();
        return changed;
    }

    bool moveDown() {
        transpose();
        reverseRows();
        bool changed = moveLeft();
        reverseRows();
        transpose();
        return changed;
    }

    // 随机在空位生成新块：90% 概率 2，10% 概率 4
    void spawnRandom() {
        std::vector<std::pair<int, int>> empty;
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                if (grid[r][c] == 0)
                    empty.push_back({r, c});
        if (empty.empty()) return;
        std::pair<int, int> pos = empty[rand() % empty.size()];
        grid[pos.first][pos.second] = (rand() % 100 < 90) ? 2 : 4;
    }

    // 判断游戏是否结束：没空位且没有相邻相等 → 结束
    bool isGameOver() const {
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++) {
                if (grid[r][c] == 0) return false;
                if (c < 3 && grid[r][c] == grid[r][c + 1]) return false;
                if (r < 3 && grid[r][c] == grid[r + 1][c]) return false;
            }
        return true;
    }

    // 是否已经合成 2048
    bool hasWon() const {
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                if (grid[r][c] >= 2048) return true;
        return false;
    }

    // 打印棋盘
    void print() const {
        std::cout << "\n================ 2048 ================\n";
        std::cout << "  得分: " << score << "\n\n";
        for (int r = 0; r < 4; r++) {
            std::cout << "  ";
            for (int c = 0; c < 4; c++) {
                int v = grid[r][c];
                if (v == 0)
                    std::cout << std::setw(6) << ".";
                else
                    std::cout << tileColor(v) << std::setw(6) << v << RESET;
            }
            std::cout << "\n\n";
        }
    }

private:
    int grid[4][4];
    int score;

    // 转置（行列互换）
    void transpose() {
        for (int r = 0; r < 4; r++)
            for (int c = r + 1; c < 4; c++)
                std::swap(grid[r][c], grid[c][r]);
    }

    // 每一行左右翻转
    void reverseRows() {
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 2; c++)
                std::swap(grid[r][c], grid[r][3 - c]);
    }
};

// 单元测试（验证四个方向与结束判断）
void runTests() {
    // [2,2,2,2] 左移 → [4,4,0,0]（每个只合并一次）
    Board b;
    b.set(0, 0, 2); b.set(0, 1, 2); b.set(0, 2, 2); b.set(0, 3, 2);
    b.moveLeft();
    assert(b.get(0, 0) == 4 && b.get(0, 1) == 4 && b.get(0, 2) == 0 && b.get(0, 3) == 0);

    // [2,2,4,4] 左移 → [4,8,0,0]
    Board c;
    c.set(0, 0, 2); c.set(0, 1, 2); c.set(0, 2, 4); c.set(0, 3, 4);
    c.moveLeft();
    assert(c.get(0, 0) == 4 && c.get(0, 1) == 8 && c.get(0, 2) == 0 && c.get(0, 3) == 0);

    // 右移：[2,2,2,2] → [0,0,4,4]
    Board r;
    r.set(0, 0, 2); r.set(0, 1, 2); r.set(0, 2, 2); r.set(0, 3, 2);
    r.moveRight();
    assert(r.get(0, 3) == 4 && r.get(0, 2) == 4 && r.get(0, 1) == 0 && r.get(0, 0) == 0);

    // 上移：一列 [2,2,2,2] → [4,4,0,0]
    Board u;
    u.set(0, 0, 2); u.set(1, 0, 2); u.set(2, 0, 2); u.set(3, 0, 2);
    u.moveUp();
    assert(u.get(0, 0) == 4 && u.get(1, 0) == 4 && u.get(2, 0) == 0 && u.get(3, 0) == 0);

    // 下移：一列 [2,2,2,2] → [0,0,4,4]
    Board d;
    d.set(0, 0, 2); d.set(1, 0, 2); d.set(2, 0, 2); d.set(3, 0, 2);
    d.moveDown();
    assert(d.get(3, 0) == 4 && d.get(2, 0) == 4 && d.get(1, 0) == 0 && d.get(0, 0) == 0);

    // 结束判断：满盘且无相邻相等 → 结束
    Board over;
    int vals[4][4] = {{2, 4, 2, 4}, {4, 2, 4, 2}, {2, 4, 2, 4}, {4, 2, 4, 2}};
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            over.set(i, j, vals[i][j]);
    assert(over.isGameOver() == true);
    over.set(0, 1, 2); // 造一对相邻相等
    assert(over.isGameOver() == false);

    std::cout << "All tests passed!\n" << std::endl;
}

int main() {
    runTests();

    srand((unsigned)time(nullptr));

    Board game;
    game.spawnRandom();
    game.spawnRandom();

    Board previous = game; // 用于撤销（保存上一步）
    bool won = false;

    while (true) {
        clearScreen();
        game.print();
        std::cout << "  W/A/S/D 或方向键移动 | U 撤销 | Q 退出\n";

        char key = readKey();
        char k = (char)std::tolower((unsigned char)key);
        if (k == 'q') break;
        if (k == 'u') { game = previous; continue; }

        previous = game;
        bool moved = false;
        switch (k) {
            case 'a': moved = game.moveLeft();  break;
            case 'd': moved = game.moveRight(); break;
            case 'w': moved = game.moveUp();    break;
            case 's': moved = game.moveDown();  break;
            default:  continue;                 // 无效按键，直接重来
        }

        if (!moved) continue;   // 这一步没动，不生成新块

        game.spawnRandom();

        if (!won && game.hasWon()) {
            won = true;
            clearScreen();
            game.print();
            std::cout << "  🎉 你合成了 2048！继续冲击更高分吧！\n";
        }

        if (game.isGameOver()) {
            clearScreen();
            game.print();
            std::cout << "  游戏结束！最终得分: " << game.getScore() << "\n";
            std::cout << "  按任意键退出...\n";
            readKey();
            break;
        }
    }

    return 0;
}
