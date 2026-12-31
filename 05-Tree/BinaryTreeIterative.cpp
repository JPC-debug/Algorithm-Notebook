
#include <iostream>
#include <string>
#include <stack>
#include <queue>
using namespace std;

/*
 * 二叉树非递归遍历及应用
 *
 * 1. 非递归前序遍历
 * 2. 非递归中序遍历
 * 3. 非递归后序遍历
 * 4. 层序遍历
 * 5. 根据括号表示建立二叉树
 */

// ==================== 1. 结点定义 ====================

struct TreeNode {
    char data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(char x)
        : data(x), left(nullptr), right(nullptr) {}
};

// ==================== 2. 前序遍历 ====================

void preOrder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    stack<TreeNode*> s;
    s.push(root);

    while (!s.empty()) {
        TreeNode* p = s.top();
        s.pop();

        cout << p->data << " ";

        // 右孩子先入栈，左孩子后入栈
        if (p->right != nullptr) {
            s.push(p->right);
        }

        if (p->left != nullptr) {
            s.push(p->left);
        }
    }
}

// ==================== 3. 中序遍历 ====================

void inOrder(TreeNode* root) {
    stack<TreeNode*> s;
    TreeNode* p = root;

    while (p != nullptr || !s.empty()) {

        // 沿左链向下，将经过的结点入栈
        while (p != nullptr) {
            s.push(p);
            p = p->left;
        }

        // 左子树处理完成，访问当前结点
        p = s.top();
        s.pop();

        cout << p->data << " ";

        // 进入右子树
        p = p->right;
    }
}

// ==================== 4. 后序遍历 ====================

// 栈结点中额外记录是否已经进入右子树
struct StackNode {
    TreeNode* ptr;
    bool rightStarted;
};

void postOrder(TreeNode* root) {
    stack<StackNode> s;
    TreeNode* p = root;

    while (p != nullptr || !s.empty()) {

        // 沿左链向下
        while (p != nullptr) {
            s.push({p, false});
            p = p->left;
        }

        // 使用引用，直接修改栈顶元素
        StackNode& w = s.top();

        if (!w.rightStarted) {
            // 左子树已处理，转向右子树
            w.rightStarted = true;
            p = w.ptr->right;
        } else {
            // 左右子树均已处理，访问根结点
            cout << w.ptr->data << " ";
            s.pop();
        }
    }
}

void postOrder(TreeNode* root) {//这个好记，双栈法。
    if (root == nullptr)
        return;

    stack<TreeNode*> s1, s2;
    s1.push(root);

    while (!s1.empty()) {
        TreeNode* p = s1.top();
        s1.pop();

        s2.push(p);

        // 左孩子先入栈，右孩子后入栈
        if (p->left != nullptr)
            s1.push(p->left);

        if (p->right != nullptr)
            s1.push(p->right);
    }

    // 逆序输出
    while (!s2.empty()) {
        cout << s2.top()->data << " ";
        s2.pop();
    }
}

// ==================== 5. 层序遍历 ====================

void levelOrder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        TreeNode* p = q.front();
        q.pop();

        cout << p->data << " ";

        // 按照从左到右的顺序加入队列
        if (p->left != nullptr) {
            q.push(p->left);
        }

        if (p->right != nullptr) {
            q.push(p->right);
        }
    }
}

// ==================== 6. 括号表示建树 ====================

// 输入为合法括号序列，结点值为单个字符
// 不包含空格，使用#作为结束标记
// 例如：A(B(D,E),C(,F))#
TreeNode* buildFromBracket(const string& str) {
    stack<TreeNode*> s;

    TreeNode* root = nullptr;
    TreeNode* p = nullptr;

    int flag = 0;  // 1表示左孩子，2表示右孩子

    for (char ch : str) {
        if (ch == '#') {
            break;
        }

        switch (ch) {
            case '(':
                // 保存当前双亲，开始建立左子树
                s.push(p);
                flag = 1;
                break;

            case ',':
                // 左子树结束，开始建立右子树
                flag = 2;
                break;

            case ')':
                // 当前双亲的子树已经建立完毕
                s.pop();
                break;

            default:
                // 创建新的二叉树结点
                p = new TreeNode(ch);

                if (s.empty()) {
                    root = p;
                } else if (flag == 1) {
                    s.top()->left = p;
                } else {
                    s.top()->right = p;
                }
                break;
        }
    }

    return root;
}

// ==================== 7. 释放二叉树 ====================

void destroy(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    destroy(root->left);
    destroy(root->right);

    delete root;
}

// ==================== 8. 测试程序 ====================

int main() {
    string str = "A(B(D,E),C(,F))#";

    TreeNode* root = buildFromBracket(str);

    cout << "前序：";
    preOrder(root);
    cout << '\n';

    cout << "中序：";
    inOrder(root);
    cout << '\n';

    cout << "后序：";
    postOrder(root);
    cout << '\n';

    cout << "层序：";
    levelOrder(root);
    cout << '\n';

    destroy(root);
    root = nullptr;

    return 0;
}

/*
 * 时间复杂度：
 * 四种遍历均为O(n)。
 * 括号表示建树为O(m)，m为输入字符串长度。
 *
 * 辅助空间复杂度：
 * 前序、中序、后序遍历均为O(h)。
 * 括号表示建树使用O(h)的辅助栈空间。
 * 层序遍历为O(w)，w为二叉树最大宽度。
 *
 * 易错点：
 * 1. 前序遍历先压入右孩子，再压入左孩子。
 * 2. 中序遍历的外层循环使用逻辑或。
 * 3. 后序遍历需要区分子树处理阶段。
 * 4. 修改栈顶元素时注意使用引用。
 * 5. 层序遍历先加入左孩子，再加入右孩子。
 * 6. 括号建树时栈顶保存当前双亲。
 */
