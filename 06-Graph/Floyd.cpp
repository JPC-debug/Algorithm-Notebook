
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const long long INF = 1LL << 60;

// ==================== 1. Floyd算法 ====================

// dist初始为带权邻接矩阵
// path[i][j]记录i到j的最短路径上j的前驱
// 要求图中不存在负权回路
void floyd(vector<vector<long long>>& dist,
           vector<vector<int>>& path) {

    int n = static_cast<int>(dist.size());

    path.assign(n, vector<int>(n, -1));

    // 初始化前驱矩阵
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j && dist[i][j] != INF) {
                path[i][j] = i;
            }
        }
    }

    // k必须放在最外层
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                // 两段路径必须都存在
                if (dist[i][k] == INF ||
                    dist[k][j] == INF) {
                    continue;
                }

                // 判断经过k能否缩短路径
                if (dist[i][k] + dist[k][j]
                    < dist[i][j]) {

                    dist[i][j] =
                        dist[i][k] + dist[k][j];

                    // 同步更新终点j的前驱
                    path[i][j] = path[k][j];
                }
            }
        }
    }
}

// ==================== 2. 还原最短路径 ====================

// 要求顶点下标合法，且最短路径已正确计算
vector<int> getPath(
    int start,
    int end,
    const vector<vector<int>>& path
) {
    if (start == end) {
        return {start};
    }

    if (path[start][end] == -1) {
        return {};
    }

    vector<int> result;

    // 从终点沿前驱反向查找
    for (int p = end; p != start; p = path[start][p]) {
        result.push_back(p);
    }

    result.push_back(start);

    // 反转得到从起点到终点的路径
    reverse(result.begin(), result.end());

    return result;
}

// ==================== 3. 传递闭包 ====================

// a为只包含0和1的邻接矩阵
// reflexive为true时，计算自反传递闭包
vector<vector<int>> transitiveClosure(
    vector<vector<int>> a,
    bool reflexive = false
) {
    int n = static_cast<int>(a.size());

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                // 判断i能否通过k到达j
                a[i][j] = a[i][j] ||
                          (a[i][k] && a[k][j]);
            }
        }
    }

    // 自反传递闭包：对角线全部置1
    if (reflexive) {
        for (int i = 0; i < n; i++) {
            a[i][i] = 1;
        }
    }

    return a;
}

// ==================== 4. 测试程序 ====================

int main() {

    // 带权有向图的邻接矩阵
    vector<vector<long long>> dist = {
        {0,   3,   10,  INF},
        {INF, 0,   2,   8},
        {INF, INF, 0,   4},
        {INF, INF, INF, 0}
    };

    vector<vector<int>> path;

    floyd(dist, path);

    cout << "最短距离矩阵：\n";

    for (const auto& row : dist) {
        for (long long d : row) {
            if (d == INF) {
                cout << "INF ";
            } else {
                cout << d << " ";
            }
        }
        cout << '\n';
    }

    cout << "\n0到3的最短路径：";

    for (int v : getPath(0, 3, path)) {
        cout << v << " ";
    }

    cout << '\n';

    // 普通有向图的邻接矩阵
    vector<vector<int>> a = {
        {0, 1, 1, 0},
        {0, 0, 1, 1},
        {0, 0, 0, 1},
        {0, 0, 0, 0}
    };

    // 计算传递闭包A+
    vector<vector<int>> closure =
        transitiveClosure(a);

    cout << "\n传递闭包：\n";

    for (const auto& row : closure) {
        for (int v : row) {
            cout << v << " ";
        }
        cout << '\n';
    }

    return 0;
}

/*
 * 时间复杂度：
 * Floyd：O(n³)
 * Warshall：O(n³)
 *
 * 易错点：
 *
 * 1. k必须放在最外层循环。
 * 2. Floyd初始化时，对角线为0。
 * 3. 不存在的边使用INF表示。
 * 4. 松弛前判断两段路径是否可达。
 * 5. path[i][j]更新为path[k][j]。
 * 6. Floyd允许负权边，但不能有负权回路。
 * 7. 传递闭包的对角线不一定为0。
 * 8. 自反传递闭包的对角线一定为1。
 */
