// ============================================================
// Project 3: BYOW (Build Your Own World) —— C++ 控制台简化版
// 对应 CS61B sp25 proj3 的核心：随机生成世界(房间+走廊)、渲染、
// 玩家移动、存档/读档。用"随机种子"保证同一个种子生成同一个世界。
// 本文件为完整实现版（TODO 1~6 已全部填写）。
//
// 运行方法：保存后按 Run Code（或 g++ -static BYOW完整版.cpp -o a && ./a）
// 全部测试通过会打印 "All tests passed!"，然后进入 WASD 演示。
// ============================================================

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>   // std::sort
#include <cassert>
#include <fstream>
#include <string>
#include <cstdlib>     // rand, srand
#include <ctime>       // time
#ifdef _WIN32
#include <conio.h>     // _getch()：Windows 下读单个按键（无需回车）
#endif

const int WIDTH  = 40;   // 世界宽度
const int HEIGHT = 20;   // 世界高度

// 一个矩形房间：左上角 (x, y)，宽 w，高 h
struct Room {
    int x, y, w, h;
    Room(int x_, int y_, int w_, int h_) : x(x_), y(y_), w(w_), h(h_) {}
    int centerX() const { return x + w / 2; }
    int centerY() const { return y + h / 2; }
};

class World {
public:
    World() {
        // 初始全是墙 '#'，后面再挖出地板
        grid.assign(HEIGHT, std::vector<char>(WIDTH, '#'));
    }

    // 用随机种子生成一个世界（同一种子 → 同一个世界）
    void generate(long s) {
        seed = s;
        // 1) 初始化随机种子
        srand((unsigned)seed);
        // 2) 清空：grid 全部置 '#', rooms 清空
        grid.assign(HEIGHT, std::vector<char>(WIDTH, '#'));
        rooms.clear();
        // 3) 循环尝试 200 次，随机放房间
        for (int i = 0; i < 200; i++) {
            int w = rand() % 5 + 4;                    // 4~8
            int h = rand() % 5 + 4;                    // 4~8
            int x = rand() % (WIDTH - w - 2) + 1;      // 留 1 格边
            int y = rand() % (HEIGHT - h - 2) + 1;
            Room r(x, y, w, h);
            // 与已有房间都不重叠才放置
            bool overlap = false;
            for (const Room& other : rooms) {
                if (roomsOverlap(r, other)) { overlap = true; break; }
            }
            if (!overlap) {
                carveRoom(r);
                rooms.push_back(r);
            }
        }
        // 4) 按中心 x 从小到大排序
        std::sort(rooms.begin(), rooms.end(),
                  [](const Room& a, const Room& b){ return a.centerX() < b.centerX(); });
        // 5) 相邻两个房间之间连走廊
        for (int i = 0; i + 1 < (int)rooms.size(); i++) {
            carveHallway(rooms[i].centerX(), rooms[i].centerY(),
                         rooms[i + 1].centerX(), rooms[i + 1].centerY());
        }
        // 6) 玩家放在第一个房间中心
        playerX = rooms[0].centerX();
        playerY = rooms[0].centerY();
        grid[playerY][playerX] = '@';
    }

    // 在屏幕上打印世界
    void render() {
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                std::cout << grid[y][x];
            }
            std::cout << "\n";
        }
    }

    // 玩家移动：'w'上 's'下 'a'左 'd'右，目标格是地板 '.' 才能走
    void movePlayer(char dir) {
        int nx = playerX, ny = playerY;
        if (dir == 'w')      ny = playerY - 1;
        else if (dir == 's') ny = playerY + 1;
        else if (dir == 'a') nx = playerX - 1;
        else if (dir == 'd') nx = playerX + 1;
        else return;                              // 非法输入不动

        // 越界，或目标格是墙，则不动
        if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) return;
        if (grid[ny][nx] == '#') return;

        grid[playerY][playerX] = '.';
        playerX = nx;
        playerY = ny;
        grid[playerY][playerX] = '@';
    }

    // 存档：把 seed 和玩家坐标写进文件
    void save(const std::string& filename) {
        std::ofstream f(filename);
        f << seed << "\n";
        f << playerX << " " << playerY << "\n";
    }

    // 读档：读 seed 重新生成，再恢复玩家坐标
    void load(const std::string& filename) {
        std::ifstream f(filename);
        long s;
        int px, py;
        f >> s >> px >> py;
        generate(s);                          // 用种子重建世界
        grid[playerY][playerX] = '.';         // 清掉自动放的玩家
        playerX = px;
        playerY = py;
        grid[playerY][playerX] = '@';
    }

    // ---- 下面几个是"测试辅助"，已经写好，不用改 ----

    // 世界是否连通（玩家能走到所有地板）
    bool isConnected() {
        return countReachableFloor(playerX, playerY) == totalFloor();
    }

    // 两个世界是否完全一致（网格 + 玩家坐标）
    bool sameWorld(const World& other) {
        if (playerX != other.playerX || playerY != other.playerY) return false;
        for (int y = 0; y < HEIGHT; y++)
            for (int x = 0; x < WIDTH; x++)
                if (grid[y][x] != other.grid[y][x]) return false;
        return true;
    }

    // 当前世界地板总数（'#' 以外的格子）
    int totalFloor() {
        int cnt = 0;
        for (int y = 0; y < HEIGHT; y++)
            for (int x = 0; x < WIDTH; x++)
                if (grid[y][x] != '#') cnt++;
        return cnt;
    }

private:
    // TODO 1：两个房间是否重叠（含 1 格间隙）？重叠返回 true
    bool roomsOverlap(const Room& a, const Room& b) {
        // 把 a 的四条边向外扩 1 格（留缝）
        int aLeft   = a.x - 1;
        int aRight  = a.x + a.w;
        int aTop    = a.y - 1;
        int aBottom = a.y + a.h;

        // 不相交当且仅当：一个完全在另一个的左侧/右侧/上方/下方
        bool noOverlap = aRight < b.x
                      || aLeft  > b.x + b.w - 1
                      || aBottom < b.y
                      || aTop   > b.y + b.h - 1;
        return !noOverlap;
    }

    // TODO 2：把房间 r 覆盖的区域全部画成地板 '.'
    void carveRoom(const Room& r) {
        for (int y = r.y; y <= r.y + r.h - 1; y++)
            for (int x = r.x; x <= r.x + r.w - 1; x++)
                grid[y][x] = '.';
    }

    // TODO 3：画 L 形走廊，连接 (x1,y1) 和 (x2,y2)（1 格宽地板线）
    void carveHallway(int x1, int y1, int x2, int y2) {
        // 先横后竖
        int xa = std::min(x1, x2), xb = std::max(x1, x2);
        for (int x = xa; x <= xb; x++) grid[y1][x] = '.';
        int ya = std::min(y1, y2), yb = std::max(y1, y2);
        for (int y = ya; y <= yb; y++) grid[y][x2] = '.';
    }

    // 测试用：从 (sx,sy) 出发能走到多少格地板（BFS 洪水填充）
    int countReachableFloor(int sx, int sy) {
        std::vector<std::vector<bool>> visited(HEIGHT, std::vector<bool>(WIDTH, false));
        std::queue<std::pair<int,int>> q;
        q.push({sx, sy});
        visited[sy][sx] = true;
        int cnt = 0;
        int dx[4] = {0, 0, -1, 1};
        int dy[4] = {-1, 1, 0, 0};
        while (!q.empty()) {
            auto p = q.front(); q.pop();
            int x = p.first, y = p.second;
            cnt++;
            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i], ny = y + dy[i];
                if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) continue;
                if (visited[ny][nx]) continue;
                if (grid[ny][nx] == '#') continue;
                visited[ny][nx] = true;
                q.push({nx, ny});
            }
        }
        return cnt;
    }

    std::vector<std::vector<char>> grid;   // [y][x]，'#' 墙，'.' 地板，'@' 玩家
    std::vector<Room> rooms;
    int playerX, playerY;
    long seed;
};

// ---- 测试 ----
void testWorldGeneration() {
    World w;
    w.generate(12345);
    assert(w.totalFloor() > 0);    // 挖出了地板
    assert(w.isConnected());       // 整个世界连通（房间都被走廊连起来了）
    std::cout << "  [1/2] 世界生成 OK（房间 + 走廊 + 连通）" << std::endl;
}

void testSaveLoad() {
    World a;
    a.generate(777);
    a.movePlayer('d');            // 往右走一格
    a.save("byow_save.txt");

    World b;
    b.generate(999);              // 先生成一个别的世界
    b.load("byow_save.txt");      // 读档后应和 a 完全一致

    assert(a.sameWorld(b));
    std::cout << "  [2/2] 存档 / 读档 OK（同种子世界一致）" << std::endl;
}

int main() {
    testWorldGeneration();
    testSaveLoad();
    std::cout << "All tests passed!" << std::endl;

    // 交互演示：生成一个世界，WASD 移动，q 退出
    World w;
    w.generate(2024);

#ifdef _WIN32
    // Windows：用 _getch() 实现"按一下就走一步"，不用回车
    while (true) {
        system("cls");                      // 清屏，画面固定在一个屏幕里
        w.render();
        std::cout << "\n按 w/a/s/d 移动，q 退出\n";
        std::cout.flush();                  // 先把画面刷出来再等按键
        int key = _getch();
        if (key == 'q' || key == 'Q' || key == -1) break;  // -1=读不到输入（非终端环境）
        if (key >= 'A' && key <= 'Z') key += ('a' - 'A'); // 大写转小写
        w.movePlayer((char)key);
    }
#else
    // 其它平台：退回用 std::cin 逐行读取
    std::cout << "\n===== 按 w/a/s/d 移动，q 退出（每次回车确认）=====\n";
    w.render();
    char c;
    while (std::cin >> c) {
        if (c == 'q') break;
        w.movePlayer(c);
        w.render();
    }
#endif
    return 0;
}
