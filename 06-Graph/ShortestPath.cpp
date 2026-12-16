
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <functional>
#include <utility>
using namespace std;

const long long INF = 1LL << 60;

// ==================== 1. 边结构 ====================

struct Edge {
    int u;  // 起点
    int v;  // 终点
    int w;  // 边权
};

// ==================== 2. Dijkstra算法 ====================

// 邻接表 + 小根堆
// 要求所有边权非负
vector<long long> dijkstra(
    const vector<vector<pair<int, int>>>& adj,
    int start,
    vector<int>& parent
) {
    int n = adj.size();

    vector<long long> dist(n, INF);
    vector<bool> visited(n, false);

    parent.assign(n, -1);

    // first保存累计距离，second保存顶点下标
    priority_queue<
        pair<long long, int>,
        vector<pair<long long, int>>,
        greater<pair<long long, int>>
    > pq;

    // 初始化源点
    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {

        // 取出距离源点最近的候选顶点
        auto [d, u] = pq.top();
        pq.pop();

        // 已确定最短距离，跳过旧记录
        if (visited[u]) {
            continue;
        }

        visited[u] = true;

        // 遍历当前顶点的所有出边
        for (auto [v, w] : adj[u]) {

            // 松弛：经过u到达v是否更短
            if (!visited[v] && d + w < dist[v]) {

                dist[v] = d + w;
                parent[v] = u;

                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

// ==================== 3. Bellman-Ford算法 ====================

// 允许负权边
// 返回false表示存在从源点可达的负权回路
bool bellmanFord(
    int n,
    const vector<Edge>& edges,
    int start,
    vector<long long>& dist,
    vector<int>& parent
) {
    dist.assign(n, INF);
    parent.assign(n, -1);

    dist[start] = 0;

    // 最多进行n-1轮松弛
    for (int i = 0; i < n - 1; i++) {

        bool updated = false;

        for (const Edge& e : edges) {

            // 起点可达，且新路径更短
            if (dist[e.u] != INF &&
                dist[e.u] + e.w < dist[e.v]) {

                dist[e.v] = dist[e.u] + e.w;
                parent[e.v] = e.u;

                updated = true;
            }
        }

        // 本轮没有更新，可以提前结束
        if (!updated) {
            break;
        }
    }

    // 再遍历一轮，检测可达负权回路
    for (const Edge& e : edges) {

        if (dist[e.u] != INF &&
            dist[e.u] + e.w < dist[e.v]) {

            return false;
        }
    }

    return true;
}

// ==================== 4. 还原最短路径 ====================

// 要求最短路径已正确计算
vector<int> getPath(
    int start,
    int end,
    const vector<int>& parent
) {
    vector<int> path;

    // 从终点沿前驱不断向上寻找
    for (int p = end; p != -1; p = parent[p]) {

        path.push_back(p);

        if (p == start) {
            break;
        }
    }

    // 没有找到源点，说明不可达
    if (path.back() != start) {
        return {};
    }

    // 将终点到源点的顺序反转
    reverse(path.begin(), path.end());

    return path;
}

// ==================== 5. 打印最短距离 ====================

void printDist(const vector<long long>& dist) {

    for (size_t i = 0; i < dist.size(); i++) {

        cout << "顶点 " << i << ": ";

        if (dist[i] == INF) {
            cout << "INF\n";
        } else {
            cout << dist[i] << '\n';
        }
    }
}

// ==================== 6. 测试程序 ====================

int main() {
    int n = 5;

    // 课件中的非负权有向图
    vector<Edge> edges = {
        {0, 1, 10},
        {0, 3, 30},
        {0, 4, 100},
        {1, 2, 50},
        {3, 2, 20},
        {3, 4, 60},
        {2, 4, 10}
    };

    // 建立带权邻接表
    vector<vector<pair<int, int>>> adj(n);

    for (const Edge& e : edges) {

        // 有向图只插入单向连接
        adj[e.u].push_back({e.v, e.w});
    }

    vector<int> parent;

    // 测试Dijkstra
    cout << "Dijkstra算法：\n";

    vector<long long> dist =
        dijkstra(adj, 0, parent);

    printDist(dist);

    // 输出0到4的具体路径
    cout << "0到4的最短路径：";

    vector<int> path = getPath(0, 4, parent);

    for (int v : path) {
        cout << v << " ";
    }

    cout << '\n';

    // 测试带有负权边的有向图
    vector<Edge> negativeEdges = {
        {0, 1, 7},
        {0, 2, 5},
        {1, 2, -5}
    };

    cout << "\nBellman-Ford算法：\n";

    if (bellmanFord(
            3, negativeEdges, 0, dist, parent)) {

        printDist(dist);

    } else {
        cout << "存在可达的负权回路\n";
    }

    return 0;
}

/*
 * 复杂度：
 *
 * Dijkstra（邻接表+小根堆）：
 * 简单连通图中 O(e log n)
 *
 * Bellman-Ford（边集合）：O(ne)
 *
 * 易错点：
 *
 * 1. dist[start]初始化为0，其余为INF。
 * 2. Dijkstra不能保证处理负权边的正确性。
 * 3. Dijkstra堆中存放的是累计距离和顶点。
 * 4. 不要在入堆时就将visited设为true。
 * 5. Bellman-Ford需要检查边的起点是否可达。
 * 6. 松弛时同步更新parent。
 * 7. Bellman-Ford发现可达负权回路时，
 *    不使用其parent数组还原路径。
 */
