#include <iostream>
#include <cassert>
#include <cstdlib>
#include <ctime>

// 2048 棋盘（4x4，0 表示空格）
class Board {
public:
    Board() {
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                grid[r][c] = 0;
    }

    // 测试用
    void set(int r, int c, int v) { grid[r][c] = v; }
    int get(int r, int c) const { return grid[r][c]; }

    // 左移 + 合并（核心）
    void moveLeft() {
        for (int r = 0; r < 4; r++) {
            // TODO 1: 压缩——非零数字往左挤，去掉 0（双指针法）
            int write = 0;
            for (int c = 0; c < 4; c++) {
                if (grid[r][c] != 0) {
                    grid[r][write] = grid[r][c];
                    if (write != c) grid[r][c] = 0;
                    write++;
                }
            }

            // TODO 2: 合并——相邻相等就合并（左×2 右清零），每个只合并一次
            for (int c = 0; c < 3; c++) {
                if (grid[r][c] != 0 && grid[r][c] == grid[r][c + 1]) {
                    grid[r][c] *= 2;
                    grid[r][c + 1] = 0;
                }
            }

            // TODO 3: 再压缩一次
            write = 0;
            for (int c = 0; c < 4; c++) {
                if (grid[r][c] != 0) {
                    grid[r][write] = grid[r][c];
                    if (write != c) grid[r][c] = 0;
                    write++;
                }
            }
        }
    }

    void print() {
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 4; c++)
                std::cout << grid[r][c] << "\t";
            std::cout << std::endl;
        }
    }

    // 随机在空位生成新块
    void spawnRandom() {
        // TODO 4: 找空位，随机挑一个，90% 放 2，10% 放 4
        int empties[16][2];
        int count = 0;
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                if (grid[r][c] == 0) {
                    empties[count][0] = r;
                    empties[count][1] = c;
                    count++;
                }
        if (count == 0) return;

        int idx = rand() % count;
        int value = (rand() % 100 < 90) ? 2 : 4;
        grid[empties[idx][0]][empties[idx][1]] = value;
    }

    // 判断结束
    bool isGameOver() {
        // TODO 5: 有空位→没结束；有相邻相等→没结束；否则结束
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++) {
                if (grid[r][c] == 0) return false;
                if (c < 3 && grid[r][c] == grid[r][c + 1]) return false;
                if (r < 3 && grid[r][c] == grid[r + 1][c]) return false;
            }
        return true;
    }

private:
    int grid[4][4];
};

int main() {
    // 测试 1：[2,2,2,2] 左移 → [4,4,0,0]
    Board b;
    b.set(0, 0, 2); b.set(0, 1, 2); b.set(0, 2, 2); b.set(0, 3, 2);
    b.moveLeft();
    assert(b.get(0, 0) == 4 && b.get(0, 1) == 4 && b.get(0, 2) == 0 && b.get(0, 3) == 0);

    // 测试 2：[2,2,4,4] 左移 → [4,8,0,0]
    Board c;
    c.set(0, 0, 2); c.set(0, 1, 2); c.set(0, 2, 4); c.set(0, 3, 4);
    c.moveLeft();
    assert(c.get(0, 0) == 4 && c.get(0, 1) == 8 && c.get(0, 2) == 0 && c.get(0, 3) == 0);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
