#include <iostream>
#include <cassert>
#include <cstdlib>
#include <ctime>

// 2048 游戏棋盘（4x4，0 表示空格）
class Board {
public:
    Board() {
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                grid[r][c] = 0;
    }

    // 测试用：设置某格
    void set(int r, int c, int v) { grid[r][c] = v; }
    // 测试用：读取某格
    int get(int r, int c) const { return grid[r][c]; }

    // 左移 + 合并（核心）
    void moveLeft() {
        for (int r = 0; r < 4; r++) {
            // TODO 1: 压缩——把这一行的非零数字往左挤，去掉中间的 0
            //         （双指针：一个"写"指针，一个"读"指针，读到非零就写到写指针位置）

            // TODO 2: 合并——从左往右，相邻两个相等就合并（左边×2，右边清零）
            //         注意：每个方块一轮只能合并一次（合并后要跳过刚合并的那对）

            // TODO 3: 再压缩一次（合并后中间又出现了 0）
        }
    }

    // 打印棋盘
    void print() {
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 4; c++)
                std::cout << grid[r][c] << "\t";
            std::cout << std::endl;
        }
    }

    // 随机在空位生成新块
    void spawnRandom() {
        // TODO 4: 找出所有空位（值为 0），随机挑一个，90% 放 2，10% 放 4
    }

    // 判断游戏是否结束
    bool isGameOver() {
        // TODO 5: 还有空位 → 没结束
        //         有相邻两个相等（横着或竖着）→ 没结束
        //         否则 → 结束
    }

private:
    int grid[4][4];
};

int main() {
    // 测试 1：[2,2,2,2] 左移 → [4,4,0,0]（每个只合并一次）
    Board b;
    b.set(0, 0, 2); b.set(0, 1, 2); b.set(0, 2, 2); b.set(0, 3, 2);
    b.moveLeft();
    assert(b.get(0, 0) == 4);
    assert(b.get(0, 1) == 4);
    assert(b.get(0, 2) == 0);
    assert(b.get(0, 3) == 0);

    // 测试 2：[2,2,4,4] 左移 → [4,8,0,0]
    Board c;
    c.set(0, 0, 2); c.set(0, 1, 2); c.set(0, 2, 4); c.set(0, 3, 4);
    c.moveLeft();
    assert(c.get(0, 0) == 4);
    assert(c.get(0, 1) == 8);
    assert(c.get(0, 2) == 0);
    assert(c.get(0, 3) == 0);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
