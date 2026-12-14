
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

/*
 * 二叉树：递归遍历及基本操作
 *
 * 1. 前序递归建树
 * 2. 前序、中序、后序遍历
 * 3. 结点计数、叶子计数、求高度
 * 4. 查找双亲
 * 5. 深拷贝与判断相等
 * 6. 括号表示与缩进表示
 * 7. 递归释放
 */

// ==================== 1. 结点定义 ====================

struct TreeNode {
    char data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(char x)
        : data(x), left(nullptr), right(nullptr) {}
};

// ==================== 2. 递归建树 ====================

// 输入为合法的前序序列，#代表空子树
// pos使用引用，使所有递归共享读取位置
TreeNode* buildTree(const string& s, int& pos) {
    if (pos >= static_cast<int>(s.size())) {
        return nullptr;
    }

    char ch = s[pos++];

    if (ch == '#') {
        return nullptr;
    }

    TreeNode* root = new TreeNode(ch);

    root->left = buildTree(s, pos);
    root->right = buildTree(s, pos);

    return root;
}

// ==================== 3. 前序遍历 ====================

void preOrder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    cout << root->data << " ";
    preOrder(root->left);
    preOrder(root->right);
}

// ==================== 4. 中序遍历 ====================

void inOrder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    inOrder(root->left);
    cout << root->data << " ";
    inOrder(root->right);
}

// ==================== 5. 后序遍历 ====================

void postOrder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    postOrder(root->left);
    postOrder(root->right);
    cout << root->data << " ";
}

// ==================== 6. 统计结点数量 ====================

int countNodes(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }

    return countNodes(root->left)
         + countNodes(root->right) + 1;
}

// ==================== 7. 统计叶子数量 ====================

int countLeaves(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }

    // 左右孩子均为空，说明是叶子结点
    if (root->left == nullptr &&
        root->right == nullptr) {
        return 1;
    }

    return countLeaves(root->left)
         + countLeaves(root->right);
}

// ==================== 8. 求二叉树高度 ====================

int height(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }

    return max(height(root->left),
               height(root->right)) + 1;
}

// ==================== 9. 查找结点双亲 ====================前序思想！！！

TreeNode* findParent(TreeNode* root,
                     TreeNode* target) {
    if (root == nullptr ||
        target == nullptr ||
        root == target) {
        return nullptr;
    }

    if (root->left == target ||
        root->right == target) {
        return root;
    }

    // 优先搜索左子树
    TreeNode* p = findParent(root->left, target);

    if (p != nullptr) {
        return p;
    }

    return findParent(root->right, target);
}

// ==================== 10. 深拷贝 ====================前序思想！！！

TreeNode* copyTree(TreeNode* root) {
    if (root == nullptr) {
        return nullptr;
    }

    // 创建新结点，而不是直接复制指针
    TreeNode* p = new TreeNode(root->data);

    p->left = copyTree(root->left);
    p->right = copyTree(root->right);

    return p;
}

// ==================== 11. 判断相等 ====================

bool equal(TreeNode* a, TreeNode* b) {
    if (a == nullptr || b == nullptr) {
        return a == b;
    }

    return a->data == b->data
        && equal(a->left, b->left)
        && equal(a->right, b->right);
}

// ==================== 12. 括号表示 ====================

void printTree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    cout << root->data;

    if (root->left != nullptr ||
        root->right != nullptr) {

        cout << "(";
        printTree(root->left);

        cout << ",";
        printTree(root->right);

        cout << ")";
    }
}

// ==================== 13. 缩进表示 ====================

// level表示当前层次，根结点从第1层开始
void printIndented(TreeNode* root, int level = 1) {
    cout << string(3 * (level - 1), ' ');

    if (root == nullptr) {
        cout << "#" << endl;
        return;
    }

    cout << root->data << endl;

    printIndented(root->left, level + 1);
    printIndented(root->right, level + 1);
}

// ==================== 14. 释放二叉树 ====================后序思想！！！

void destroy(TreeNode*& root) {
    if (root == nullptr) {
        return;
    }

    // 后序释放：先释放子树，再释放根
    destroy(root->left);
    destroy(root->right);

    delete root;
    root = nullptr;
}

// ==================== 15. 测试程序 ====================

int main() {
    string s = "ABD##E##C##";
    int pos = 0;

    TreeNode* root = buildTree(s, pos);

    cout << "前序遍历：";
    preOrder(root);
    cout << endl;

    cout << "中序遍历：";
    inOrder(root);
    cout << endl;

    cout << "后序遍历：";
    postOrder(root);
    cout << endl;

    cout << "结点数量：" << countNodes(root) << endl;
    cout << "叶子数量：" << countLeaves(root) << endl;
    cout << "树的高度：" << height(root) << endl;

    // 查找结点E的双亲
    TreeNode* target = root->left->right;
    TreeNode* parent = findParent(root, target);

    if (parent != nullptr) {
        cout << "E的双亲：" << parent->data << endl;
    }

    // 复制二叉树并判断是否相等
    TreeNode* copy = copyTree(root);

    cout << "复制后是否相等："
         << boolalpha << equal(root, copy) << endl;

    cout << "括号表示：";
    printTree(root);
    cout << endl;

    cout << "缩进表示：" << endl;
    printIndented(root);

    // 两棵树分别释放
    destroy(root);
    destroy(copy);

    cout << "释放后是否为空："
         << (root == nullptr) << endl;

    return 0;
}

/*
 * 复杂度分析：
 *
 * n：结点数量
 * h：二叉树高度
 *
 * 建树、三种遍历、求高度、结点计数：
 * 时间复杂度均为O(n)，递归栈空间为O(h)。
 *
 * 查找双亲、比较、复制、释放：
 * 最坏时间复杂度为O(n)，按处理规模计算。
 *
 * 深拷贝还需要O(n)的新结点空间。
 *
 * 缩进输出需要额外计算输出的空格数量。
 *
 * 易错点：
 *
 * 1. 递归函数必须有空结点终止条件。
 * 2. 建树时pos必须由各层递归共享。
 * 3. 求高度取max，求数量使用加法。
 * 4. 深拷贝必须重新创建结点。
 * 5. 释放二叉树必须先释放孩子。
 * 6. destroy使用指针引用，以便将原指针置空。
 */
