#include <iostream>
#include <vector>
#include <utility>
using namespace std;

/*
 * 迷宫搜索：递归 DFS 与显式栈 DFS
 * 0 表示道路，1 表示墙壁，允许八方向移动（包括对角线）。
 * 只寻找任意一条路径，不保证最短。
 * 时间复杂度 O(n*m)，辅助空间 O(n*m)。
 */

const int N = 105;
int maze[N][N];
bool mark[N][N];
int n, m, ex, ey;
vector<pair<int, int>> path;

int dx[8] = {-1, -1, 0, 1, 1, 1, 0, -1};
int dy[8] = {0, 1, 1, 1, 0, -1, -1, -1};

// 1. 判断位置是否合法：先检查边界，再访问数组
bool valid(int x, int y) {
    return x >= 0 && x < n && y >= 0 && y < m &&
           maze[x][y] == 0 && !mark[x][y];
}

// 每次独立搜索前重置状态
void reset() {
    path.clear();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            mark[i][j] = false;
        }
    }
}

// 2. 递归 DFS
bool dfsRecursive(int x, int y) {
    if (!valid(x, y)) return false;

    mark[x][y] = true;
    path.push_back({x, y});

    if (x == ex && y == ey) return true;

    // for 控制搜索分支，递归负责深入搜索
    for (int i = 0; i < 8; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (dfsRecursive(nx, ny)) return true;
    }

    // 所有方向均失败，撤销路径并返回上一层
    path.pop_back();
    return false;
}

// 3. 非递归 DFS：保存坐标及下一个待尝试的方向
struct Frame {
    int x, y, dir;
};

bool dfsIterative(int sx, int sy) {
    if (!valid(sx, sy)) return false;

    // vector 模拟栈，便于最后按顺序输出路径
    vector<Frame> st;
    st.push_back({sx, sy, 0});
    mark[sx][sy] = true;

    while (!st.empty()) {
        Frame& cur = st.back();

        if (cur.x == ex && cur.y == ey) {
            for (const Frame& f : st) {
                path.push_back({f.x, f.y});
            }
            return true;
        }

        // 所有方向都已尝试，回退到上一层
        if (cur.dir == 8) {
            st.pop_back();
            continue;
        }

        // 先取当前方向，再保存下次要尝试的方向
        int d = cur.dir++;
        int nx = cur.x + dx[d];
        int ny = cur.y + dy[d];

        if (valid(nx, ny)) {
            mark[nx][ny] = true;
            st.push_back({nx, ny, 0});
            // push_back 后不再使用旧的 cur 引用
        }
    }

    return false;
}

// 4. 输出搜索结果
void printPath(bool found) {
    if (!found) {
        cout << "无可行路径\n";
        return;
    }

    for (const auto& p : path) {
        cout << "(" << p.first << "," << p.second << ") ";
    }
    cout << endl;
}

// 5. 测试程序：输入行列、迷宫、入口和出口坐标（从0开始）
int main() {
    if (!(cin >> n >> m) || n <= 0 || n > N || m <= 0 || m > N)
        return 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> maze[i][j];
        }
    }

    int sx, sy;
    if (!(cin >> sx >> sy >> ex >> ey)) return 0;

    reset();
    cout << "递归版本：";
    printPath(dfsRecursive(sx, sy));

    reset();
    cout << "非递归版本：";
    printPath(dfsIterative(sx, sy));
}

/*
 * 易错点：
 * 1. 先检查边界，再访问 maze 和 mark。
 * 2. return false 只结束当前递归层。
 * 3. 寻找任意一条路径时，回退只撤销 path，不撤销 mark。
 * 4. 枚举所有简单路径时才需要撤销访问标记。
 * 5. 非递归版本要保存每层的 dir，避免重复尝试方向。
 * 6. 两种版本独立运行前都需要 reset()。
 * 7. 若只允许四方向，需修改方向数组及循环上限。
 */
