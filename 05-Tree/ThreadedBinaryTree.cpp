
#include <iostream>
#include <string>
using namespace std;

/*
 * 中序线索二叉树
 *
 * ltag、rtag：
 * 0表示孩子指针，1表示线索指针
 *
 * 包含线索化、前驱后继查找、遍历、
 * 插入右孩子、删除右孩子及内存释放。
 */

// ==================== 1. 结点定义 ====================

struct ThreadNode {
    char data;
    ThreadNode* left;
    ThreadNode* right;

    int ltag;
    int rtag;

    ThreadNode(char x)
        : data(x), left(nullptr), right(nullptr),
          ltag(0), rtag(0) {}
};

// ==================== 2. 建立普通二叉树 ====================

// 根据合法的前序序列建立二叉树
// #表示空子树
ThreadNode* buildTree(const string& s, int& pos) {
    if (pos >= static_cast<int>(s.size())) {
        return nullptr;
    }

    char ch = s[pos++];

    if (ch == '#') {
        return nullptr;
    }

    ThreadNode* p = new ThreadNode(ch);

    p->left = buildTree(s, pos);
    p->right = buildTree(s, pos);

    return p;
}

// ==================== 3. 中序线索化 ====================

// pre记录中序遍历中的上一个结点
void createInThread(ThreadNode* p, ThreadNode*& pre) {
    if (p == nullptr) {
        return;
    }

    createInThread(p->left, pre);

    // 建立当前结点的前驱线索
    if (p->left == nullptr) {
        p->left = pre;
        p->ltag = 1;
    }

    // 建立前驱结点的后继线索
    if (pre != nullptr && pre->right == nullptr) {
        pre->right = p;
        pre->rtag = 1;
    }

    pre = p;

    createInThread(p->right, pre);
}

// 只能对尚未线索化的二叉树调用一次
void makeInThread(ThreadNode* root) {
    ThreadNode* pre = nullptr;

    createInThread(root, pre);

    // 处理最后一个结点的后继
    if (pre != nullptr) {
        pre->right = nullptr;
        pre->rtag = 1;
    }
}

// ==================== 4. 第一个结点 ====================

ThreadNode* first(ThreadNode* p) {
    // 沿真正的左孩子指针向下
    while (p != nullptr && p->ltag == 0) {
        p = p->left;
    }

    return p;
}

// ==================== 5. 最后一个结点 ====================

ThreadNode* last(ThreadNode* p) {
    while (p != nullptr && p->rtag == 0) {
        p = p->right;
    }

    return p;
}

// ==================== 6. 中序后继 ====================

ThreadNode* nextNode(ThreadNode* p) {
    if (p == nullptr) {
        return nullptr;
    }

    // 有后继线索就直接返回
    if (p->rtag == 1) {
        return p->right;
    }

    // 否则寻找右子树的第一个结点
    return first(p->right);
}

// ==================== 7. 中序前驱 ====================

ThreadNode* priorNode(ThreadNode* p) {
    if (p == nullptr) {
        return nullptr;
    }

    if (p->ltag == 1) {
        return p->left;
    }

    return last(p->left);
}

// ==================== 8. 中序遍历 ====================

void inOrder(ThreadNode* root) {
    for (ThreadNode* p = first(root);
         p != nullptr;
         p = nextNode(p)) {

        cout << p->data << " ";
    }
}

// ==================== 9. 逆中序遍历 ====================

void reverseInOrder(ThreadNode* root) {
    for (ThreadNode* p = last(root);
         p != nullptr;
         p = priorNode(p)) {

        cout << p->data << " ";
    }
}

// ==================== 10. 利用中序线索进行前序遍历 ====================

// 寻找前序遍历中的后继
// 注意：当前树是中序线索二叉树
ThreadNode* nextPre(ThreadNode* p) {
    if (p == nullptr) {
        return nullptr;
    }

    if (p->ltag == 0) {
        return p->left;
    }

    // 沿中序后继线索回溯
    while (p != nullptr && p->rtag == 1) {
        p = p->right;
    }

    return p == nullptr ? nullptr : p->right;
}

void preOrder(ThreadNode* root) {
    for (ThreadNode* p = root;
         p != nullptr;
         p = nextPre(p)) {

        cout << p->data << " ";
    }
}

// ==================== 11. 插入右孩子 ====================

void insertRight(ThreadNode* t, char x) {
    if (t == nullptr) {
        return;
    }

    ThreadNode* r = new ThreadNode(x);

    // 新结点的前驱是t
    r->left = t;
    r->ltag = 1;

    // 继承原来的右指针和标记
    r->right = t->right;
    r->rtag = t->rtag;

    // 原来存在右子树，需要修改其中的前驱线索
    if (t->rtag == 0) {
        ThreadNode* p = first(t->right);
        p->left = r;
    }

    t->right = r;
    t->rtag = 0;
}

// ==================== 12. 删除右孩子 ====================

// 仅删除t的右孩子结点，保留其子树
bool deleteRight(ThreadNode* t) {
    if (t == nullptr ||
        t->rtag == 1 ||
        t->right == nullptr) {

        return false;
    }

    ThreadNode* r = t->right;

    bool hasLeft = (r->ltag == 0);
    bool hasRight = (r->rtag == 0);

    // 情况1：r是叶子结点
    if (!hasLeft && !hasRight) {
        t->right = r->right;
        t->rtag = 1;
    }

    // 情况2：r只有右孩子
    else if (!hasLeft && hasRight) {
        ThreadNode* p = first(r->right);

        // 右子树第一个结点继承r的前驱
        p->left = r->left;

        t->right = r->right;
    }

    // 情况3：r只有左孩子
    else if (hasLeft && !hasRight) {
        ThreadNode* p = last(r->left);

        // 左子树最后一个结点继承r的后继
        p->right = r->right;

        t->right = r->left;
    }

    // 情况4：r同时拥有左右孩子
    else {
        ThreadNode* p = last(r->left);
        ThreadNode* q = first(r->right);

        // 将右子树接到左子树的最右结点
        p->right = r->right;
        p->rtag = 0;

        // 修改原右子树的前驱线索
        q->left = p;

        t->right = r->left;
    }

    delete r;

    return true;
}

// ==================== 13. 释放线索二叉树 ====================

void destroy(ThreadNode* root) {
    if (root == nullptr) {
        return;
    }

    // 只能沿真正的孩子指针递归
    // 绝对不能沿线索递归释放
    if (root->ltag == 0) {
        destroy(root->left);
    }

    if (root->rtag == 0) {
        destroy(root->right);
    }

    delete root;
}

// ==================== 14. 测试程序 ====================

int main() {
    string s = "ABD##E##C##";
    int pos = 0;

    // 建立普通二叉树
    ThreadNode* root = buildTree(s, pos);

    // 进行中序线索化
    makeInThread(root);

    cout << "中序：";
    inOrder(root);
    cout << '\n';

    cout << "逆中序：";
    reverseInOrder(root);
    cout << '\n';

    cout << "前序：";
    preOrder(root);
    cout << '\n';

    // 查找结点E的前驱和后继
    ThreadNode* e = root->left->right;

    cout << "E的前驱："
         << priorNode(e)->data << '\n';

    cout << "E的后继："
         << nextNode(e)->data << '\n';

    // 给A插入右孩子X
    insertRight(root, 'X');

    cout << "插入X：";
    inOrder(root);
    cout << '\n';

    // 删除A的右孩子X
    deleteRight(root);

    cout << "删除X：";
    inOrder(root);
    cout << '\n';

    destroy(root);
    root = nullptr;

    return 0;
}

/*
 * 复杂度分析：
 *
 * 中序线索化：O(n)，递归栈空间O(h)
 * 查找单个前驱或后继：最坏O(h)
 * 完整中序遍历：O(n)，辅助空间O(1)
 * 插入右孩子：最坏O(h)
 * 删除右孩子：最坏O(h)
 * 释放整棵树：O(n)
 *
 * 易错点：
 *
 * 1. tag为0表示孩子，为1表示线索。
 * 2. pre必须使用指针引用。
 * 3. 线索化后需要单独处理最后一个结点。
 * 4. 已线索化的树不能重复执行线索化。
 * 5. 查找孩子和遍历时必须判断tag。
 * 6. 插入删除需要同时维护指针和标记。
 * 7. 释放时不能沿线索指针递归。
 */
