
#include <iostream>
#include <vector>
#include <string>
using namespace std;

/*
 * 图的存储结构
 *
 * 1. 邻接矩阵
 * 2. 链式邻接表
 * 3. STL邻接表
 *
 * 顶点下标从0开始。
 * 支持有向图、无向图以及带权图。
 */

const int INF = 1000000000;

// ==================== 1. 邻接矩阵 ====================

class GraphMatrix {
private:
    int n;
    bool directed;

    string vertices;
    vector<vector<int>> edge;

public:
    GraphMatrix(const string& data, bool dir = false)
        : n(static_cast<int>(data.size())),
          directed(dir),
          vertices(data),
          edge(n, vector<int>(n, INF)) {

        // 对角线初始化为0
        for (int i = 0; i < n; i++) {
            edge[i][i] = 0;
        }
    }

    // 判断两个顶点之间是否存在边
    bool hasEdge(int u, int v) const {
        return u != v && edge[u][v] != INF;
    }

    // 插入边
    void insertEdge(int u, int v, int w = 1) {
        edge[u][v] = w;

        if (!directed) {
            edge[v][u] = w;
        }
    }

    // 删除边
    void removeEdge(int u, int v) {
        if (u == v) return;

        edge[u][v] = INF;

        if (!directed) {
            edge[v][u] = INF;
        }
    }

    // 获取顶点数据
    char getValue(int v) const {
        return vertices[v];
    }

    // 获取边权，不存在的边返回INF
    int getWeight(int u, int v) const {
        return edge[u][v];
    }

    // 获取第一个邻接顶点
    int getFirstNeighbor(int v) const {
        for (int i = 0; i < n; i++) {
            if (hasEdge(v, i)) {
                return i;
            }
        }

        return -1;
    }

    // 获取下一个邻接顶点
    int getNextNeighbor(int v, int w) const {
        for (int i = w + 1; i < n; i++) {
            if (hasEdge(v, i)) {
                return i;
            }
        }

        return -1;
    }

    // 打印邻接矩阵
    void print() const {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (edge[i][j] == INF) {
                    cout << "INF\t";
                } else {
                    cout << edge[i][j] << '\t';
                }
            }

            cout << '\n';
        }
    }
};

// ==================== 2. 链式邻接表 ====================

// 边结点
struct Edge {
    int dest;
    int cost;
    Edge* link;

    Edge(int d, int w)
        : dest(d), cost(w), link(nullptr) {}
};

// 顶点结点
struct Vertex {
    char data;
    Edge* adj;

    Vertex(char x)
        : data(x), adj(nullptr) {}
};

class GraphList {
private:
    vector<Vertex> nodes;
    bool directed;

    // 单链表头插法，插入一条有向边
    void addArc(int u, int v, int w) {
        Edge* p = new Edge(v, w);

        p->link = nodes[u].adj;
        nodes[u].adj = p;
    }

public:
    GraphList(const string& data, bool dir = false)
        : directed(dir) {

        for (char ch : data) {
            nodes.emplace_back(ch);
        }
    }

    // 禁止浅拷贝，避免多个对象重复释放边结点
    GraphList(const GraphList&) = delete;
    GraphList& operator=(const GraphList&) = delete;

    // 插入边
    void insertEdge(int u, int v, int w = 1) {
        addArc(u, v, w);

        // 无向边需要保存两个边结点
        if (!directed) {
            addArc(v, u, w);
        }
    }

    // 获取顶点数据
    char getValue(int v) const {
        return nodes[v].data;
    }

    // 获取边的权值
    int getWeight(int u, int v) const {
        if (u == v) return 0;

        Edge* p = nodes[u].adj;

        while (p != nullptr) {
            if (p->dest == v) {
                return p->cost;
            }

            p = p->link;
        }

        return INF;
    }

    // 获取第一个邻接顶点
    int getFirstNeighbor(int v) const {
        Edge* p = nodes[v].adj;

        return p == nullptr ? -1 : p->dest;
    }

    // 获取指定邻接顶点之后的下一个顶点
    int getNextNeighbor(int v, int w) const {
        Edge* p = nodes[v].adj;

        while (p != nullptr && p->dest != w) {
            p = p->link;
        }

        if (p != nullptr && p->link != nullptr) {
            return p->link->dest;
        }

        return -1;
    }

    // 打印邻接表
    void print() const {
        for (const Vertex& vertex : nodes) {
            cout << vertex.data << ": ";

            for (Edge* p = vertex.adj;
                 p != nullptr;
                 p = p->link) {

                cout << nodes[p->dest].data
                     << "(" << p->cost << ") -> ";
            }

            cout << "NULL\n";
        }
    }

    // 析构函数：逐条释放所有边链表
    ~GraphList() {
        for (Vertex& vertex : nodes) {
            Edge* p = vertex.adj;

            while (p != nullptr) {
                Edge* next = p->link;

                delete p;
                p = next;
            }

            vertex.adj = nullptr;
        }
    }
};

// ==================== 3. 测试程序 ====================

int main() {
    GraphMatrix gm("ABCD");
    GraphList gl("ABCD");

    // 建立同一张无向图
    gm.insertEdge(0, 1, 5);
    gm.insertEdge(0, 3, 8);
    gm.insertEdge(1, 2, 3);

    gl.insertEdge(0, 1, 5);
    gl.insertEdge(0, 3, 8);
    gl.insertEdge(1, 2, 3);

    cout << "邻接矩阵：\n";
    gm.print();

    cout << "\n邻接表：\n";
    gl.print();

    // 遍历邻接矩阵中A的所有邻接顶点
    cout << "\nA的邻接顶点：";

    for (int v = gm.getFirstNeighbor(0);
         v != -1;
         v = gm.getNextNeighbor(0, v)) {

        cout << gm.getValue(v) << ' ';
    }

    cout << '\n';

    return 0;
}

/*
 * ==================== STL邻接表 ====================
 *
 * 无权图：
 *
 * vector<vector<int>> adj(n);
 * adj[u].push_back(v);
 * adj[v].push_back(u);  // 无向图
 *
 * 遍历邻接顶点：
 * for (int v : adj[u]) { ... }
 *
 * 带权图：
 *
 * vector<vector<pair<int, int>>> adj(n);
 * adj[u].push_back({v, w});
 * adj[v].push_back({u, w});  // 无向图
 *
 * 遍历邻接顶点：
 * for (auto [v, w] : adj[u]) { ... }
 *
 * 使用pair时建议包含<utility>。
 */
