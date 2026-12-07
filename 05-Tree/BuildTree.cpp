/*
 * 算法名称：二叉树的递归建立
 *
 * 建树方式：先序遍历（根、左、右）
 * 使用 -1 表示空节点
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(n)，包含节点存储
 * 递归栈空间复杂度：O(h)，h 为树的高度
 */

#include <iostream>
using namespace std;

// 定义二叉树节点
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) {
        val = x;
        left = nullptr;
        right = nullptr;
    }
};

// 递归建立二叉树
TreeNode* buildTree() {
    int x;
    cin >> x;

    // 递归终止条件
    if (x == -1) {
        return nullptr;
    }

    // 创建当前节点
    TreeNode* root = new TreeNode(x);

    // 建立左子树
    root->left = buildTree();

    // 建立右子树
    root->right = buildTree();

    return root;
}

// 先序遍历
void preorder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    cout << root->val << " ";
    preorder(root->left);
    preorder(root->right);
}

// 释放二叉树
void destroyTree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    TreeNode* root = buildTree();

    preorder(root);
    cout << endl;

    destroyTree(root);

    return 0;
}

/*
 * 测试输入：
 * 1 2 4 -1 -1 5 -1 -1 3 -1 6 -1 -1
 *
 * 测试输出：
 * 1 2 4 5 3 6
 *
 * 常见易错点：
 *
 * 1. 不要忘记初始化左右孩子为 nullptr。
 * 2. 遇到 -1 时直接返回 nullptr。
 * 3. 必须先建立左子树，再建立右子树。
 * 4. 不要忘记 return root。
 * 5. buildTree 返回的是节点指针，而不是节点的值。
 * 6. 每个空孩子都需要用 -1 表示。
 * 7. 使用 new 创建的节点需要释放。
 * 8. -1 作为空节点标记时，不能作为有效节点值。
 */