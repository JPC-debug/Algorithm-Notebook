
#include <iostream>
using namespace std;

/*
 * 数据结构：循环队列（Circular Queue）
 *
 * front指向队头元素。
 * rear指向队尾元素的下一个位置。
 * 牺牲一个存储位置区分队空和队满。
 */

const int MAXSIZE = 100;

// ==================== 1. 队列定义 ====================

struct CircularQueue {
    int data[MAXSIZE];
    int front = 0;
    int rear = 0;
};

// ==================== 2. 判空与判满 ====================

bool isEmpty(const CircularQueue& Q) {
    return Q.front == Q.rear;
}

bool isFull(const CircularQueue& Q) {
    return (Q.rear + 1) % MAXSIZE == Q.front;
}

// ==================== 3. 进队 ====================

bool enqueue(CircularQueue& Q, int x) {
    if (isFull(Q)) {
        return false;
    }

    // 先存入元素，再移动队尾指针
    Q.data[Q.rear] = x;
    Q.rear = (Q.rear + 1) % MAXSIZE;

    return true;
}

// ==================== 4. 出队 ====================

bool dequeue(CircularQueue& Q, int& x) {
    if (isEmpty(Q)) {
        return false;
    }

    // 先取出队头元素，再移动队头指针
    x = Q.data[Q.front];
    Q.front = (Q.front + 1) % MAXSIZE;

    return true;
}

// ==================== 5. 获取队头 ====================

// 只读取，不删除
bool getFront(const CircularQueue& Q, int& x) {
    if (isEmpty(Q)) {
        return false;
    }

    x = Q.data[Q.front];

    return true;
}

// ==================== 6. 获取队列长度 ====================

int size(const CircularQueue& Q) {
    return (Q.rear - Q.front + MAXSIZE) % MAXSIZE;
}

// ==================== 7. 清空队列 ====================

void clear(CircularQueue& Q) {
    Q.front = Q.rear = 0;
}

// ==================== 8. 遍历队列 ====================

void print(const CircularQueue& Q) {
    // 注意：不能直接使用普通的i++
    for (int i = Q.front; i != Q.rear;
         i = (i + 1) % MAXSIZE) {

        cout << Q.data[i] << " ";
    }

    cout << endl;
}

// ==================== 9. 测试程序 ====================

int main() {
    CircularQueue Q;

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
 * 判空判满： O(1)
 * 清空队列： O(1)
 * 遍历：     O(n)
 *
 * 常见易错点：
 *
 * 1. front指向队头元素。
 * 2. rear指向队尾元素的下一个位置。
 * 3. 进队和出队均需要使用取模运算。
 * 4. 数组容量为MAXSIZE，实际容量为MAXSIZE-1。
 * 5. 进队前判满，出队前判空。
 * 6. 计算长度时不要遗漏加MAXSIZE。
 * 7. 遍历时也需要使用取模运算。
 */
