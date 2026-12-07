/*
 * 算法名称：深度优先搜索（DFS）
 *
 * 存储方式：邻接矩阵
 * 顶点编号：1 ~ n
 *
 * 适用场景：
 * 1. 图的遍历
 * 2. 判断顶点之间的连通性
 * 3. 统计无向图的连通分量
 * 4. 记录 DFS 遍历序列
 *
 * 时间复杂度：O(n^2)
 * 空间复杂度：O(n^2)
 * 递归栈空间复杂度：O(n)
 */

#include <iostream>
#include <vector>
using namespace std;

const int N = 205;

int A[N][N];
bool visited[N];
int n, m;

vector<vector<int>> ans;

// DFS 核心模板
void dfs(int u, vector<int>& path) {
    visited[u] = true;
    path.push_back(u);

    for (int v = 1; v <= n; v++) {
        if (A[u][v] && !visited[v]) {
            dfs(v, path);
        }
    }
}

int main() {
    cin >> n >> m;

    // 建立邻接矩阵
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        A[u][v] = A[v][u] = 1;
    }

    // 遍历整张图，寻找所有连通分量
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            vector<int> path;

            dfs(i, path);

            ans.push_back(path);
        }
    }

    // 输出连通分量数量
    cout << ans.size() << endl;

    // 输出每个连通分量的 DFS 序列
    for (int i = 0; i < ans.size(); i++) {
        for (int j = 0; j < ans[i].size(); j++) {
            if (j > 0) cout << " ";
            cout << ans[i][j];
        }
        cout << endl;
    }

    return 0;
}

/*
 * 常见易错点：
 *
 * 1. 进入 DFS 后立即标记 visited[u]。
 * 2. 忘记标记 visited 可能导致无限递归。
 * 3. 无向图需要对两个方向赋值。
 * 4. path 必须使用引用传递 vector<int>&。
 * 5. 递归回溯时不恢复 visited，也不删除 path 元素。
 * 6. 一轮完整 DFS 只能遍历一个连通分量。
 * 7. 遍历整张图需要在 DFS 外部添加 for 循环。
 * 8. 顶点编号从 1 开始，vector 下标从 0 开始。
 * 9. 函数参数之间使用逗号，而不是分号。
 */