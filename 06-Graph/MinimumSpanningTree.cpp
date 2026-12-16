
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <utility>
using namespace std;

// ==================== 边结点 ====================

struct Edge {
    int u;
    int v;
    int w;
};

// 小根堆比较规则
struct Compare {
    bool operator()(const Edge& a,
                    const Edge& b) const {
        return a.w > b.w;// 小根堆：权值小的边优先，值小优先级高
    }
};

// ==================== 并查集 ====================

class UnionFind {
private:
    vector<int> parent;

public:
    UnionFind(int n) : parent(n, -1) {}

    // 查找根结点，路径压缩
    int find(int x) {
        if (parent[x] < 0) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    // 按集合规模合并
    bool unite(int x, int y) {
        x = find(x);
        y = find(y);

        if (x == y) {
            return false;
        }

        if (parent[x] > parent[y]) {
            swap(x, y);
        }

        parent[x] += parent[y];
        parent[y] = x;

        return true;
    }
};

// ==================== Kruskal ====================

void kruskal(int n, vector<Edge> edges) {
    UnionFind uf(n);

    // 按照边权从小到大排序
    sort(edges.begin(), edges.end(),
         [](const Edge& a, const Edge& b) {
             return a.w < b.w;
         });

    int count = 0;
    long long total = 0;

    for (const Edge& e : edges) {

        // 两个顶点不连通时，才选中该边
        if (uf.unite(e.u, e.v)) {
            total += e.w;
            count++;

            cout << e.u << " -- " << e.v
                 << " : " << e.w << '\n';

            if (count == n - 1) {
                break;
            }
        }
    }

    if (count == n - 1) {
        cout << "总权值：" << total << '\n';
    } else {
        cout << "不存在最小生成树\n";
    }
}

// ==================== Prim ====================

void prim(const vector<vector<pair<int, int>>>& adj,
          int start) {

    int n = static_cast<int>(adj.size());//等价于 int n = adj.size()(隐藏转换);前者是显示转换

    if (start < 0 || start >= n) {
        return;
    }

    vector<bool> visited(n, false);

    priority_queue<Edge, vector<Edge>, Compare> pq;

    // 将起始顶点加入生成树
    visited[start] = true;

    for (auto [v, w] : adj[start]) {
        pq.push({start, v, w});
    }

    int count = 0;
    long long total = 0;

    while (!pq.empty() && count < n - 1) {

        Edge e = pq.top();
        pq.pop();

        // 防止产生回路
        if (visited[e.v]) {
            continue;
        }

        visited[e.v] = true;
        total += e.w;
        count++;

        cout << e.u << " -- " << e.v
             << " : " << e.w << '\n';

        // 扩展新加入顶点的邻接边
        for (auto [v, w] : adj[e.v]) {
            if (!visited[v]) {
                pq.push({e.v, v, w});
            }
        }
    }

    if (count == n - 1) {
        cout << "总权值：" << total << '\n';
    } else {
        cout << "不存在最小生成树\n";
    }
}

// ==================== 测试程序 ====================

int main() {
    int n = 7;

    vector<Edge> edges = {
        {0, 1, 28},
        {0, 5, 10},
        {1, 2, 16},
        {1, 6, 14},
        {2, 3, 12},
        {3, 4, 22},
        {3, 6, 18},
        {4, 5, 25},
        {4, 6, 24}
    };

    // 建立带权邻接表
    vector<vector<pair<int, int>>> adj(n);

    for (const Edge& e : edges) {
        adj[e.u].push_back({e.v, e.w});
        adj[e.v].push_back({e.u, e.w});
    }

    cout << "Kruskal算法：\n";
    kruskal(n, edges);

    cout << "\nPrim算法：\n";
    prim(adj, 0);

    return 0;
}
