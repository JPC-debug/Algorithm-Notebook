
#include <iostream>
using namespace std;

/*
 * 二叉树的四种存储结构
 *
 * 1. 顺序存储
 * 2. 二叉链表
 * 3. 三叉链表
 * 4. 静态三叉链表
 */

// ==================== 1. 顺序存储 ====================

// 本节顺序存储从下标1开始
int leftIndex(int i) {
    return 2 * i;
}

int rightIndex(int i) {
    return 2 * i + 1;
}

int parentIndex(int i) {
    if (i == 1) {
        return -1;  // 根结点没有双亲
    }

    return i / 2;
}

// ==================== 2. 二叉链表 ====================

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x)
        : val(x), left(nullptr), right(nullptr) {}
};

// 手动建立一棵示例二叉树
TreeNode* buildTree() {
    TreeNode* root = new TreeNode(1);

    root->left = new TreeNode(2);
    root->right = new TreeNode(3);

    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    return root;
}

// 递归释放二叉树：先释放孩子，再释放自己
void destroy(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    destroy(root->left);
    destroy(root->right);

    delete root;
}

// ==================== 3. 三叉链表 ====================

struct TriNode {
    int val;
    TriNode* left;
    TriNode* right;
    TriNode* parent;

    TriNode(int x)
        : val(x), left(nullptr),
          right(nullptr), parent(nullptr) {}
};

// 建立一棵三叉链表形式的二叉树
TriNode* buildTriTree() {
    TriNode* root = new TriNode(1);

    root->left = new TriNode(2);
    root->left->parent = root;

    root->right = new TriNode(3);
    root->right->parent = root;

    return root;
}

// 释放时只沿孩子指针递归，不访问parent
void destroyTriTree(TriNode* root) {
    if (root == nullptr) {
        return;
    }

    destroyTriTree(root->left);
    destroyTriTree(root->right);

    delete root;
}

// ==================== 4. 静态三叉链表 ====================

struct StaticNode {
    char data;
    int parent;
    int left;
    int right;
};

// -1表示对应的结点不存在
StaticNode tree[6] = {
    {'A', -1, 1, -1},
    {'B', 0, 2, 3},
    {'C', 1, -1, -1},
    {'D', 1, 4, 5},
    {'E', 3, -1, -1},
    {'F', 3, -1, -1}
};

// ==================== 5. 测试程序 ====================

int main() {
    // 测试顺序存储
    char seq[100] = {
        '\0', 'A', 'B', 'C', 'D', 'E', 'F'
    };

    cout << "顺序存储：" << endl;
    cout << "B的双亲：" << seq[parentIndex(2)] << endl;
    cout << "B的左孩子：" << seq[leftIndex(2)] << endl;
    cout << "B的右孩子：" << seq[rightIndex(2)] << endl;

    // 测试二叉链表
    TreeNode* root = buildTree();

    cout << "\n二叉链表：" << endl;
    cout << "根结点：" << root->val << endl;
    cout << "左孩子：" << root->left->val << endl;
    cout << "左孩子的右孩子："
         << root->left->right->val << endl;

    destroy(root);
    root = nullptr;

    // 测试三叉链表
    TriNode* triRoot = buildTriTree();
    TriNode* p = triRoot->left;

    cout << "\n三叉链表：" << endl;
    cout << "当前结点：" << p->val << endl;
    cout << "双亲结点：" << p->parent->val << endl;

    destroyTriTree(triRoot);
    triRoot = nullptr;

    // 测试静态三叉链表
    cout << "\n静态三叉链表：" << endl;

    int i = 1;

    cout << "当前结点：" << tree[i].data << endl;
    cout << "双亲：" << tree[tree[i].parent].data << endl;
    cout << "左孩子：" << tree[tree[i].left].data << endl;
    cout << "右孩子：" << tree[tree[i].right].data << endl;

    return 0;
}

/*
 * 易错点：
 *
 * 1. 顺序存储需要区分从0还是从1开始编号。
 * 2. 访问孩子前应检查下标或指针是否有效。
 * 3. 三叉链表必须手动维护parent指针。
 * 4. 静态链表用-1表示空链接。
 * 5. 释放三叉链表时不能沿parent递归，
 *    否则会在双亲和孩子之间反复递归。
 *
 * 本示例的测试代码访问的均为已知存在的结点。
 */
