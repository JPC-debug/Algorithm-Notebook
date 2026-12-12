
#include <iostream>
using namespace std;

/*
 * 数据结构：链式栈（Linked Stack）
 *
 * 使用不带附加头结点的单链表。
 * top始终指向栈顶元素。
 */

// ==================== 1. 结点定义 ====================

struct Node {
    int data;
    Node* next;

    Node(int x) {
        data = x;
        next = nullptr;
    }
};

// ==================== 2. 栈的定义 ====================

struct LinkedStack {
    Node* top = nullptr;
    int count = 0;
};

// ==================== 3. 判空 ====================

bool isEmpty(const LinkedStack& S) {
    return S.top == nullptr;
}

// ==================== 4. 进栈 ====================

// 使用单链表头插法
void push(LinkedStack& S, int x) {
    Node* p = new Node(x);

    p->next = S.top;
    S.top = p;

    S.count++;
}

// ==================== 5. 出栈 ====================

bool pop(LinkedStack& S, int& x) {
    if (isEmpty(S)) {
        return false;
    }

    // 保存待删除的栈顶结点
    Node* p = S.top;
    x = p->data;

    // 更新栈顶指针
    S.top = p->next;

    delete p;
    S.count--;

    return true;
}

// ==================== 6. 获取栈顶 ====================

bool getTop(const LinkedStack& S, int& x) {
    if (isEmpty(S)) {
        return false;
    }

    x = S.top->data;

    return true;
}

// ==================== 7. 获取长度 ====================

int size(const LinkedStack& S) {
    return S.count;
}

// ==================== 8. 遍历栈 ====================

void print(const LinkedStack& S) {
    Node* p = S.top;

    while (p != nullptr) {
        cout << p->data << " ";
        p = p->next;
    }

    cout << endl;
}

// ==================== 9. 清空栈 ====================

void clear(LinkedStack& S) {
    while (S.top != nullptr) {
        Node* p = S.top;
        S.top = p->next;

        delete p;
    }

    S.count = 0;
}

// ==================== 10. 测试程序 ====================

int main() {
    LinkedStack S;

    push(S, 10);
    push(S, 20);
    push(S, 30);

    cout << "当前栈：";
    print(S);

    int x;

    if (getTop(S, x)) {
        cout << "栈顶元素：" << x << endl;
    }

    if (pop(S, x)) {
        cout << "出栈元素：" << x << endl;
    }

    cout << "出栈后：";
    print(S);

    cout << "栈的长度：" << size(S) << endl;

    clear(S);

    cout << "是否为空：" << boolalpha
         << isEmpty(S) << endl;

    return 0;
}

/*
 * 预期输出：
 *
 * 当前栈：30 20 10
 * 栈顶元素：30
 * 出栈元素：30
 * 出栈后：20 10
 * 栈的长度：2
 * 是否为空：true
 *
 * 时间复杂度：
 *
 * 进栈：     O(1)
 * 出栈：     O(1)
 * 获取栈顶： O(1)
 * 判空：     O(1)
 * 获取长度： O(1)
 * 清空栈：   O(n)
 * 遍历：     O(n)
 *
 * 常见易错点：
 *
 * 1. top指向首元结点，而不是附加头结点。
 * 2. 进栈使用头插法，不是尾插法。
 * 3. 出栈前需要判断栈是否为空。
 * 4. 先更新top，再释放原来的栈顶。
 * 5. 清空栈需要逐个释放动态结点。
 * 6. count需要随进栈和出栈更新。
 * 7. 不要直接复制LinkedStack对象，
 *    否则两个对象会共享同一批动态结点。
 */
