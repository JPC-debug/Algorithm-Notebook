/*
 * 算法名称：邻接矩阵（Adjacency Matrix）
 *
 * 适用场景：
 * 1. 存储无向简单图
 * 2. 判断两个顶点之间是否存在边
 * 3. 计算顶点度数
 * 4. 统计孤立顶点
 *
 * 顶点编号：1 ~ n
 *
 * 建图时间复杂度：O(m)
 * 遍历时间复杂度：O(n^2)
 * 空间复杂度：O(n^2)
 */

#include <iostream>
using namespace std;

const int N = 205;

int A[N][N];
int degree[N];
int n, m;

int main() {
    cin >> n >> m;

    // 建立无向图的邻接矩阵
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        A[u][v] = A[v][u] = 1;
    }

    // 遍历邻接矩阵，计算顶点度数
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            degree[i] += A[i][j];

            if (j > 1) cout << " ";
            cout << A[i][j];
        }
        cout << endl;
    }

    // 输出度数，统计孤立顶点
    int count = 0;

    for (int i = 1; i <= n; i++) {
        if (i > 1) cout << " ";
        cout << degree[i];

        if (degree[i] == 0) {
            count++;
        }
    }

    cout << endl;
    cout << count << endl;

    return 0;
}

/*
 * 常见易错点：
 *
 * 1. 无向图的邻接矩阵必须对称。
 * 2. 全局数组默认初始化为 0。
 * 3. 顶点从 1 开始编号，因此舍弃下标 0。
 * 4. 无向简单图的顶点度数等于对应行的元素之和。
 * 5. 孤立顶点的度数为 0。
 * 6. 数组容量必须大于最大顶点编号。
 */