
#include <iostream>
using namespace std;

// ==================== 1. 结点定义 ====================

struct Node {
    int data;
    Node* next;

    Node(int x) {
        data = x;
        next = nullptr;
    }
};

// ==================== 2. 初始化 ====================

// 创建带头结点的空循环链表
Node* initList() {
    Node* head = new Node(0);
    head->next = head;

    return head;
}

// ==================== 3. 头插法 ====================

Node* buildFront(int n) {
    Node* head = initList();

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        Node* newNode = new Node(x);

        newNode->next = head->next;
        head->next = newNode;
    }

    return head;
}

// ==================== 4. 尾插法 ====================

Node* buildRear(int n) {
    Node* head = initList();
    Node* tail = head;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        Node* newNode = new Node(x);

        tail->next = newNode;
        tail = newNode;

        // 保持循环结构
        tail->next = head;
    }

    return head;
}

// ==================== 5. 判断是否为空 ====================

bool isEmpty(Node* head) {
    return head->next == head;
}

// ==================== 6. 遍历 ====================

void print(Node* head) {
    Node* p = head->next;

    // 返回头结点时结束遍历
    while (p != head) {
        cout << p->data << " ";
        p = p->next;
    }

    cout << endl;
}

// ==================== 7. 求链表长度 ====================

int length(Node* head) {
    int count = 0;
    Node* p = head->next;

    while (p != head) {
        count++;
        p = p->next;
    }

    return count;
}

// ==================== 8. 按值查找 ====================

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

// ==================== 9. 按位置查找 ====================

// i=0表示头结点，i=1表示首元结点
Node* locate(Node* head, int i) {
    if (i < 0) {
        return nullptr;
    }

    if (i == 0) {
        return head;
    }

    Node* p = head->next;
    int k = 1;

    // 防止超过链表长度后继续循环
    while (p != head && k < i) {
        p = p->next;
        k++;
    }

    if (p == head) {
        return nullptr;
    }

    return p;
}

// ==================== 10. 插入结点 ====================

// 在第i个位置插入元素x
bool insert(Node* head, int i, int x) {
    if (i < 1) {
        return false;
    }

    Node* p = locate(head, i - 1);

    if (p == nullptr) {
        return false;
    }

    Node* newNode = new Node(x);

    newNode->next = p->next;
    p->next = newNode;

    return true;
}

// ==================== 11. 删除结点 ====================

bool remove(Node* head, int i) {
    if (i < 1) {
        return false;
    }

    Node* p = locate(head, i - 1);

    // 防止删除头结点
    if (p == nullptr || p->next == head) {
        return false;
    }

    Node* q = p->next;
    p->next = q->next;

    delete q;

    return true;
}

// ==================== 12. 修改结点 ====================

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

// ==================== 13. 释放链表 ====================

void destroy(Node*& head) {
    if (head == nullptr) {
        return;
    }

    // 先释放所有有效数据结点
    while (head->next != head) {
        Node* q = head->next;
        head->next = q->next;
        delete q;
    }

    // 最后释放附加头结点
    delete head;
    head = nullptr;
}

// ==================== 14. 测试程序 ====================

int main() {
    int n;
    cin >> n;

    Node* head = buildRear(n);

    cout << "初始链表：";
    print(head);

    insert(head, 2, 99);

    cout << "插入后：";
    print(head);

    remove(head, 3);

    cout << "删除后：";
    print(head);

    Node* p = search(head, 30);

    if (p != nullptr) {
        cout << "查找成功：" << p->data << endl;
    }

    cout << "链表长度：" << length(head) << endl;

    destroy(head);

    return 0;
}

/*
 * 测试输入：
 *
 * 5
 * 10 20 30 40 50
 *
 * 预期输出：
 *
 * 初始链表：10 20 30 40 50
 * 插入后：10 99 20 30 40 50
 * 删除后：10 99 30 40 50
 * 查找成功：30
 * 链表长度：5
 */
