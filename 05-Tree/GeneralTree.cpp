
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

/*
 * 普通树与森林
 * 采用左孩子右兄弟表示法
 */

// ==================== 1. 结点定义 ====================

struct TreeNode {
    char data;
    TreeNode* firstChild;
    TreeNode* nextSibling;

    TreeNode(char x)
        : data(x), firstChild(nullptr),
          nextSibling(nullptr) {}
};

// ==================== 2. 建立树或森林 ====================

// data保存结点数据，parent保存双亲下标
// parent[i] == -1表示该结点是根
// 前提：双亲数组合法，与data长度相同
TreeNode* buildForest(
    const string& data,
    const vector<int>& parent
) {
    int n = static_cast<int>(data.size());

    vector<TreeNode*> nodes(n);

    // tails[i]记录结点i的最后一个孩子
    vector<TreeNode*> tails(n, nullptr);

    TreeNode* root = nullptr;
    TreeNode* rootTail = nullptr;

    // 先创建所有结点
    for (int i = 0; i < n; i++) {
        nodes[i] = new TreeNode(data[i]);
    }

    // 根据双亲关系连接结点
    for (int i = 0; i < n; i++) {
        int k = parent[i];

        // 当前结点是森林中的一棵树的根
        if (k == -1) {
            if (root == nullptr) {
                root = nodes[i];
            } else {
                rootTail->nextSibling = nodes[i];
            }

            rootTail = nodes[i];
        } else {
            // 当前结点是nodes[k]的孩子
            if (nodes[k]->firstChild == nullptr) {
                nodes[k]->firstChild = nodes[i];
            } else {
                // 接到原有孩子链的末尾
                tails[k]->nextSibling = nodes[i];
            }

            tails[k] = nodes[i];
        }
    }

    return root;
}

// ==================== 3. 树的先根遍历 ====================

void preOrder(TreeNode* p) {
    if (p == nullptr) return;

    cout << p->data << ' ';

    for (TreeNode* q = p->firstChild;
         q != nullptr;
         q = q->nextSibling) {

        preOrder(q);
    }
}

// ==================== 4. 树的后根遍历 ====================

void postOrder(TreeNode* p) {
    if (p == nullptr) return;

    for (TreeNode* q = p->firstChild;
         q != nullptr;
         q = q->nextSibling) {

        postOrder(q);
    }

    cout << p->data << ' ';
}

// ==================== 5. 森林先根遍历 ====================

void forestPreOrder(TreeNode* p) {
    for (; p != nullptr; p = p->nextSibling) {
        preOrder(p);
    }
}

// ==================== 6. 森林后根遍历 ====================

void forestPostOrder(TreeNode* p) {
    for (; p != nullptr; p = p->nextSibling) {
        postOrder(p);
    }
}

// ==================== 7. 层序遍历 ====================

// 同时适用于单棵树和森林
void levelOrder(TreeNode* root) {
    queue<TreeNode*> q;

    // 将森林中的所有根结点入队
    for (TreeNode* p = root;
         p != nullptr;
         p = p->nextSibling) {

        q.push(p);
    }

    while (!q.empty()) {
        TreeNode* t = q.front();
        q.pop();

        cout << t->data << ' ';

        // 将当前结点的所有孩子入队
        for (TreeNode* c = t->firstChild;
             c != nullptr;
             c = c->nextSibling) {

            q.push(c);
        }
    }
}

// ==================== 8. 查找结点 ====================

// 在以p为根的单棵树中寻找值为x的结点
TreeNode* findNode(TreeNode* p, char x) {
    if (p == nullptr) {
        return nullptr;
    }

    if (p->data == x) {
        return p;
    }

    // 依次搜索所有子树
    for (TreeNode* q = p->firstChild;
         q != nullptr;
         q = q->nextSibling) {

        TreeNode* r = findNode(q, x);

        if (r != nullptr) {
            return r;
        }
    }

    return nullptr;
}

// ==================== 9. 查找双亲 ====================

// 在以p为根的单棵树中寻找target的双亲
TreeNode* findParent(TreeNode* p,
                     TreeNode* target) {
    if (p == nullptr ||
        target == nullptr ||
        p == target) {

        return nullptr;
    }

    for (TreeNode* q = p->firstChild;
         q != nullptr;
         q = q->nextSibling) {

        // target是当前结点的直接孩子
        if (q == target) {
            return p;
        }

        // 继续在子树中寻找
        TreeNode* r = findParent(q, target);

        if (r != nullptr) {
            return r;
        }
    }

    return nullptr;
}

// ==================== 10. 结点计数 ====================

// 只计算以p为根的单棵树
int countNodes(TreeNode* p) {
    if (p == nullptr) return 0;

    int ans = 1;

    for (TreeNode* q = p->firstChild;
         q != nullptr;
         q = q->nextSibling) {

        ans += countNodes(q);
    }

    return ans;
}

// ==================== 11. 求高度 ====================

int height(TreeNode* p) {
    if (p == nullptr) return 0;

    int h = 0;

    for (TreeNode* q = p->firstChild;
         q != nullptr;
         q = q->nextSibling) {

        h = max(h, height(q));
    }

    return h + 1;
}

// ==================== 12. 释放树或森林 ====================

// 先递归释放所有孩子，再释放当前结点
// 使用循环处理兄弟结点
void destroyForest(TreeNode*& p) {
    while (p != nullptr) {
        // 删除当前结点前保存下一个兄弟
        TreeNode* next = p->nextSibling;

        destroyForest(p->firstChild);

        delete p;

        p = next;
    }
}

// ==================== 13. 测试程序 ====================

int main() {
    string data = "ABCDEFGHI";

    vector<int> parent = {
        -1, 0, 0, 0, 1, 1, 3, -1, 7
    };

    TreeNode* root = buildForest(data, parent);

    cout << "树的先根：";
    preOrder(root);
    cout << '\n';

    cout << "树的后根：";
    postOrder(root);
    cout << '\n';

    cout << "森林先根：";
    forestPreOrder(root);
    cout << '\n';

    cout << "森林后根：";
    forestPostOrder(root);
    cout << '\n';

    cout << "森林层序：";
    levelOrder(root);
    cout << '\n';

    cout << "第一棵树的结点数："
         << countNodes(root) << '\n';

    cout << "第一棵树的高度："
         << height(root) << '\n';

    // 查找E及其双亲
    TreeNode* e = findNode(root, 'E');
    TreeNode* p = findParent(root, e);

    if (p != nullptr) {
        cout << "E的双亲："
             << p->data << '\n';
    }

    destroyForest(root);

    return 0;
}

/*
 * 复杂度分析：
 *
 * 建树：时间O(n)，辅助空间O(n)
 * 先根、后根遍历：时间O(n)，递归栈空间O(h)
 * 层序遍历：时间O(n)，辅助空间O(w)
 * 查找结点、双亲：最坏O(n)
 * 结点计数、求高度、释放：O(n)
 *
 * n为处理的结点数量，h为普通树或森林最大高度，
 * w为同一层的最大结点数量。
 *
 * 易错点：
 *
 * 1. firstChild指向第一个孩子。
 * 2. nextSibling指向下一个兄弟。
 * 3. 普通树后根遍历对应二叉树中序遍历。
 * 4. 森林层序遍历要先将所有根结点入队。
 * 5. 释放结点前要保存下一个兄弟的地址。
 * 6. 单棵树操作不应误访问根结点的兄弟。
 */
