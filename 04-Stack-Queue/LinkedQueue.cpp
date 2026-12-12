
#include <iostream>
using namespace std;

/*
 * 数据结构：链式队列（Linked Queue）
 *
 * 使用不带附加头结点的单链表。
 * front指向第一个有效结点。
 * rear指向最后一个有效结点。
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

// ==================== 2. 队列定义 ====================

struct LinkedQueue {
    Node* front = nullptr;
    Node* rear = nullptr;
    int count = 0;
};

// ==================== 3. 判空 ====================

bool isEmpty(const LinkedQueue& Q) {
    return Q.front == nullptr;
}

// ==================== 4. 进队 ====================

// 使用单链表尾插法
void enqueue(LinkedQueue& Q, int x) {
    Node* p = new Node(x);

    if (isEmpty(Q)) {
        // 插入第一个结点
        Q.front = Q.rear = p;
    } else {
        // 将新结点接入队尾
        Q.rear->next = p;
        Q.rear = p;
    }

    Q.count++;
}

// ==================== 5. 出队 ====================

bool dequeue(LinkedQueue& Q, int& x) {
    if (isEmpty(Q)) {
        return false;
    }

    // 保存待删除的队头结点
    Node* p = Q.front;
    x = p->data;

    // 更新队头指针
    Q.front = p->next;

    delete p;

    // 删除唯一结点后，队尾也必须置空
    if (Q.front == nullptr) {
        Q.rear = nullptr;
    }

    Q.count--;

    return true;
}

// ==================== 6. 获取队头 ====================

bool getFront(const LinkedQueue& Q, int& x) {
    if (isEmpty(Q)) {
        return false;
    }

    x = Q.front->data;

    return true;
}

// ==================== 7. 获取队列长度 ====================

int size(const LinkedQueue& Q) {
    return Q.count;
}

// ==================== 8. 遍历队列 ====================

void print(const LinkedQueue& Q) {
    Node* p = Q.front;

    while (p != nullptr) {
        cout << p->data << " ";
        p = p->next;
    }

    cout << endl;
}

// ==================== 9. 清空队列 ====================

void clear(LinkedQueue& Q) {
    while (Q.front != nullptr) {
        Node* p = Q.front;
        Q.front = p->next;

        delete p;
    }

    Q.rear = nullptr;
    Q.count = 0;
}

// ==================== 10. 测试程序 ====================

int main() {
    LinkedQueue Q;

    enqueue(Q, 10);
    enqueue(Q, 20);
    enqueue(Q, 30);

    cout << "当前队列：";
    print(Q);

    int x;

    if (getFront(Q, x)) {
        cout << "队头元素：" << x << endl;
    }

    if (dequeue(Q, x)) {
        cout << "出队元素：" << x << endl;
    }

    enqueue(Q, 40);

    cout << "当前队列：";
    print(Q);

    cout << "队列长度：" << size(Q) << endl;

    clear(Q);

    cout << "是否为空：" << boolalpha
         << isEmpty(Q) << endl;

    return 0;
}

/*
 * 预期输出：
 *
 * 当前队列：10 20 30
 * 队头元素：10
 * 出队元素：10
 * 当前队列：20 30 40
 * 队列长度：3
 * 是否为空：true
 *
 * 时间复杂度：
 *
 * 进队：     O(1)
 * 出队：     O(1)
 * 获取队头： O(1)
 * 获取长度： O(1)
 * 判空：     O(1)
 * 遍历：     O(n)
 * 清空队列： O(n)
 *
 * 常见易错点：
 *
 * 1. 进队使用尾插法，出队使用头部删除。
 * 2. 插入第一个结点时同时更新front和rear。
 * 3. 删除最后一个结点时必须将rear置空。
 * 4. 出队前必须判断队列是否为空。
 * 5. count需要随进队、出队更新。
 * 6. 清空队列时需要逐个释放动态结点。
 * 7. 不要直接复制LinkedQueue对象，
 *    否则会导致两个对象共享动态结点。
 */
