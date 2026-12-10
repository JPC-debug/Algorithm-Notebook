
#include <iostream>
using namespace std;

/*
 * 数据结构：双向循环链表
 * Doubly Circular Linked List
 *
 * 本模板采用带头结点的实现方式。
 * head->next 指向首元结点。
 * head->prev 指向尾结点。
 */

// ==================== 1. 结点定义 ====================

struct Node {
    int data;
    Node* prev;
    Node* next;

    Node(int x) {
        data = x;
        prev = nullptr;
        next = nullptr;
    }
};

// ==================== 2. 初始化 ====================

// 建立空的双向循环链表：O(1)
Node* initList() {
    Node* head = new Node(0);

    head->next = head;
    head->prev = head;

    return head;
}

// ==================== 3. 判空 ====================

bool isEmpty(Node* head) {
    return head->next == head;
}

// ==================== 4. 插入结点 ====================

// 在已知结点p后面插入元素x：O(1)
bool insertAfter(Node* p, int x) {
    if (p == nullptr) {
        return false;
    }

    Node* newNode = new Node(x);

    // 修改新结点自己的两个指针
    newNode->next = p->next;
    newNode->prev = p;

    // 修改相邻结点的两个指针
    p->next = newNode;
    newNode->next->prev = newNode;

    return true;
}

// 在已知结点p前面插入元素x：O(1)
bool insertBefore(Node* p, int x) {
    if (p == nullptr) {
        return false;
    }

    return insertAfter(p->prev, x);
}

// ==================== 5. 头插法 ====================

// 在链表头部插入：O(1)
void pushFront(Node* head, int x) {
    insertAfter(head, x);
}

// 使用头插法建立链表：O(n)
Node* buildFront(int n) {
    Node* head = initList();

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        pushFront(head, x);
    }

    return head;
}

// ==================== 6. 尾插法 ====================

// 在链表尾部插入：O(1)
void pushBack(Node* head, int x) {
    insertAfter(head->prev, x);
}

// 使用尾插法建立链表：O(n)
Node* buildRear(int n) {
    Node* head = initList();

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        pushBack(head, x);
    }

    return head;
}

// ==================== 7. 正向遍历 ====================

void printForward(Node* head) {
    Node* p = head->next;

    while (p != head) {
        cout << p->data << " ";
        p = p->next;
    }

    cout << endl;
}

// ==================== 8. 反向遍历 ====================

void printBackward(Node* head) {
    Node* p = head->prev;

    while (p != head) {
        cout << p->data << " ";
        p = p->prev;
    }

    cout << endl;
}

// ==================== 9. 求链表长度 ====================

int length(Node* head) {
    int count = 0;
    Node* p = head->next;

    while (p != head) {
        count++;
        p = p->next;
    }

    return count;
}

// ==================== 10. 按值查找 ====================

Node* search(Node* head, int x) {
    Node* p = head->next;

    while (p != head) {
        if (p->data == x) {
            return p;
        }

        p = p->next;
    }

    return nullptr;
}

// ==================== 11. 按位置查找 ====================

// i=0表示头结点
// i=1表示首元结点
Node* locate(Node* head, int i) {
    if (i < 0) {
        return nullptr;
    }

    if (i == 0) {
        return head;
    }

    Node* p = head->next;
    int k = 1;

    while (p != head && k < i) {
        p = p->next;
        k++;
    }

    // 防止超过链表长度后继续循环
    if (p == head) {
        return nullptr;
    }

    return p;
}

// ==================== 12. 指定位置插入 ====================

// 在第i个位置插入元素x
bool insert(Node* head, int i, int x) {
    if (i < 1) {
        return false;
    }

    Node* p = locate(head, i - 1);

    return insertAfter(p, x);
}

// ==================== 13. 删除已知结点 ====================

// 已知待删除结点p：O(1)
bool removeNode(Node* head, Node* p) {
    if (p == nullptr || p == head) {
        return false;
    }

    // 使前驱和后继结点互相连接
    p->prev->next = p->next;
    p->next->prev = p->prev;

    delete p;

    return true;
}

// ==================== 14. 指定位置删除 ====================

bool remove(Node* head, int i) {
    if (i < 1) {
        return false;
    }

    Node* p = locate(head, i);

    return removeNode(head, p);
}

// ==================== 15. 两端删除 ====================

// 删除第一个有效结点：O(1)
bool popFront(Node* head) {
    return removeNode(head, head->next);
}

// 删除最后一个有效结点：O(1)
bool popBack(Node* head) {
    return removeNode(head, head->prev);
}

// ==================== 16. 修改结点 ====================

bool setData(Node* head, int i, int x) {
    if (i < 1) {
        return false;
    }

    Node* p = locate(head, i);

    if (p == nullptr) {
        return false;
    }

    p->data = x;

    return true;
}

// ==================== 17. 释放链表 ====================

void destroy(Node*& head) {
    if (head == nullptr) {
        return;
    }

    // 依次释放首元结点
    while (!isEmpty(head)) {
        popFront(head);
    }

    // 最后释放附加头结点
    delete head;
    head = nullptr;
}

// ==================== 18. 测试程序 ====================

int main() {
    int n;
    cin >> n;

    Node* head = buildRear(n);

    cout << "初始链表：";
    printForward(head);

    cout << "反向遍历：";
    printBackward(head);

    pushFront(head, 5);
    cout << "头插后：";
    printForward(head);

    pushBack(head, 60);
    cout << "尾插后：";
    printForward(head);

    insert(head, 3, 99);
    cout << "中间插入后：";
    printForward(head);

    remove(head, 3);
    cout << "中间删除后：";
    printForward(head);

    popFront(head);
    popBack(head);

    cout << "两端删除后：";
    printForward(head);

    Node* p = search(head, 30);

    if (p != nullptr) {
        cout << "查找成功：" << p->data << endl;
    }

    cout << "当前长度：" << length(head) << endl;

    destroy(head);

    return 0;
}

/*
 * 测试输入：
 *
 * 5
 * 10 20 30 40 50
 *
 * 预期测试输出：
 *
 * 初始链表：10 20 30 40 50
 * 反向遍历：50 40 30 20 10
 * 头插后：5 10 20 30 40 50
 * 尾插后：5 10 20 30 40 50 60
 * 中间插入后：5 10 99 20 30 40 50 60
 * 中间删除后：5 10 20 30 40 50 60
 * 两端删除后：10 20 30 40 50
 * 查找成功：30
 * 当前长度：5
 *
 *
 * 时间复杂度：
 *
 * 头部插入、删除：O(1)
 * 尾部插入、删除：O(1)
 * 已知结点插入：  O(1)
 * 已知结点删除：  O(1)
 * 指定位置增删：  O(n)
 * 按值查找：      O(n)
 * 按位置查找：    O(n)
 * 正向遍历：      O(n)
 * 反向遍历：      O(n)
 * 建立链表：      O(n)
 * 释放链表：      O(n)
 *
 *
 * 常见易错点：
 *
 * 1. 每个结点具有prev和next两个指针。
 * 2. 空表的两个指针均指向头结点自身。
 * 3. 插入需要维护四个指针。
 * 4. 删除需要修改相邻结点的两个指针。
 * 5. 必须先修改指针，再delete。
 * 6. 不能误删附加头结点。
 * 7. 遍历时返回头结点即结束。
 * 8. head->prev可以直接找到尾结点。
 * 9. 查找失败应返回nullptr。
 * 10. 本模板适用于带头结点的双向循环链表。
 */
