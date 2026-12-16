
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

/*
 * 图的遍历与连通性
 *
 * 1. 深度优先搜索 DFS
 * 2. 广度优先搜索 BFS
 * 3. 计算无向图的连通分量
 * 4. 建立DFS生成森林
 */

// ==================== 1. 插入无向边 ====================

void addEdge(vector<vector<int>>& adj, int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

// ==================== 2. 深度优先搜索 ====================

void DFS(int v,
         const vector<vector<int>>& adj,
         vector<bool>& visited) {

    // 访问当前顶点并标记
    cout << v << " ";
    visited[v] = true;

    // 递归访问所有尚未访问的邻接顶点
    for (int w : adj[v]) {
        if (!visited[w]) {
            DFS(w, adj, visited);
        }
    }
}

// ==================== 3. 广度优先搜索 ====================

void BFS(int start,
         const vector<vector<int>>& adj,
         vector<bool>& visited) {

    queue<int> q;

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        cout << v << " ";

        // 将尚未访问的邻接顶点加入队列
        for (int w : adj[v]) {
            if (!visited[w]) {
                q.push(w);

                // 入队时立即标记，防止重复入队
                visited[w] = true;
            }
        }
    }
}

// ==================== 4. 连通分量 ====================

// 适用于无向图
int countComponents(const vector<vector<int>>& adj) {
    int n = static_cast<int>(adj.size());

    vector<bool> visited(n, false);

    int count = 0;

    for (int v = 0; v < n; v++) {

        if (!visited[v]) {
            count++;

            cout << "连通分量 " << count << ": ";

            DFS(v, adj, visited);

            cout << '\n';
        }
    }

    return count;
}

// ==================== 5. DFS生成森林 ====================

// 左孩子右兄弟结点
struct TreeNode {
    int data;

    TreeNode* firstChild;
    TreeNode* nextSibling;

    TreeNode(int x)
        : data(x), firstChild(nullptr),
          nextSibling(nullptr) {}
};

// 递归建立一棵DFS生成树
TreeNode* buildDFSTree(
    int v,
    const vector<vector<int>>& adj,
    vector<bool>& visited
) {
    visited[v] = true;

    TreeNode* root = new TreeNode(v);

    // tail记录当前结点的最后一个孩子
    TreeNode* tail = nullptr;

    for (int w : adj[v]) {

        if (!visited[w]) {

            // 建立一棵新的子树
            TreeNode* child =
                buildDFSTree(w, adj, visited);

            if (root->firstChild == nullptr) {

                // 第一个孩子
                root->firstChild = child;

            } else {

                // 连接到孩子链末尾
                tail->nextSibling = child;
            }

            tail = child;
        }
    }

    return root;
}

// 建立整张无向图的DFS生成森林
TreeNode* buildDFSForest(
    const vector<vector<int>>& adj
) {
    int n = static_cast<int>(adj.size());

    vector<bool> visited(n, false);

    TreeNode* root = nullptr;
    TreeNode* tail = nullptr;

    for (int v = 0; v < n; v++) {

        if (!visited[v]) {

            TreeNode* t =
                buildDFSTree(v, adj, visited);

            // 将各棵生成树的根通过兄弟指针连接
            if (root == nullptr) {
                root = t;
            } else {
                tail->nextSibling = t;
            }

            tail = t;
        }
    }

    return root;
}

// ==================== 6. 打印生成森林 ====================

// 使用缩进展示普通树的层次关系
void printForest(TreeNode* p, int depth = 0) {
    while (p != nullptr) {

        for (int i = 0; i < depth; i++) {
            cout << "    ";
        }

        cout << p->data << '\n';

        printForest(p->firstChild, depth + 1);

        p = p->nextSibling;
    }
}

// ==================== 7. 释放生成森林 ====================

void destroyForest(TreeNode*& p) {
    while (p != nullptr) {

        // 删除前保存下一个兄弟
        TreeNode* next = p->nextSibling;

        destroyForest(p->firstChild);

        delete p;

        p = next;
    }
}

// ==================== 8. 测试程序 ====================

int main() {
    int n = 9;

    // 顶点编号0~8分别对应A~I
    vector<vector<int>> adj(n);

    addEdge(adj, 0, 1);
    addEdge(adj, 0, 2);
    addEdge(adj, 1, 3);
    addEdge(adj, 1, 4);
    addEdge(adj, 2, 5);
    addEdge(adj, 4, 5);

    addEdge(adj, 6, 7);

    // 顶点8为孤立顶点
    vector<bool> visited(n, false);

    cout << "从A开始DFS: ";
    DFS(0, adj, visited);
    cout << '\n';

    // 重新初始化访问状态
    visited.assign(n, false);

    cout << "从A开始BFS: ";
    BFS(0, adj, visited);
    cout << '\n';

    // 计算连通分量
    int count = countComponents(adj);

    cout << "连通分量数量: "
         << count << '\n';

    // 建立DFS生成森林
    TreeNode* root = buildDFSForest(adj);

    cout << "DFS生成森林:\n";
    printForest(root);

    destroyForest(root);

    return 0;
}

/*
 * 复杂度分析：
 *
 * 邻接表存储空间：O(n+e)
 * DFS遍历整图：O(n+e)
 * BFS遍历整图：O(n+e)
 * 计算连通分量：O(n+e)
 * 建立DFS生成森林：O(n+e)
 *
 * DFS递归栈：最坏O(n)
 * BFS队列：最坏O(n)
 * visited数组：O(n)
 *
 * 易错点：
 *
 * 1. DFS进入结点后立即设置visited。
 * 2. BFS入队时立即设置visited。
 * 3. 普通图遍历回溯时不能清除visited。
 * 4. 非连通图需要使用外层循环遍历。
 * 5. 求连通分量时不能重复初始化visited。
 * 6. 遍历顺序取决于邻接表中的存储顺序。
 * 7. 连通分量算法针对无向图。
 */
