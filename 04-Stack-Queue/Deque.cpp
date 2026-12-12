
#include <iostream>
using namespace std;

/*
 * 数据结构：双端队列（Deque）
 *
 * 使用循环数组实现。
 * front指向队头元素。
 * rear指向队尾元素的下一个位置。
 * 牺牲一个存储位置区分队空和队满。
 */

const int MAXSIZE = 100;

// ==================== 1. 队列定义 ====================

struct Deque {
    int data[MAXSIZE];
    int front = 0;
    int rear = 0;
};

// ==================== 2. 判空与判满 ====================

bool isEmpty(const Deque& Q) {
    return Q.front == Q.rear;
}

bool isFull(const Deque& Q) {
    return (Q.rear + 1) % MAXSIZE == Q.front;
}

// ==================== 3. 队头插入 ====================

bool pushFront(Deque& Q, int x) {
    if (isFull(Q)) {
        return false;
    }

    // 先向前移动front，再存入元素
    Q.front = (Q.front - 1 + MAXSIZE) % MAXSIZE;
    Q.data[Q.front] = x;

    return true;
}

// ==================== 4. 队尾插入 ====================

bool pushBack(Deque& Q, int x) {
    if (isFull(Q)) {
        return false;
    }

    // 先存入元素，再向后移动rear
    Q.data[Q.rear] = x;
    Q.rear = (Q.rear + 1) % MAXSIZE;

    return true;
}

// ==================== 5. 队头删除 ====================

bool popFront(Deque& Q, int& x) {
    if (isEmpty(Q)) {
        return false;
    }

    // 先取出队头元素，再移动front
    x = Q.data[Q.front];
    Q.front = (Q.front + 1) % MAXSIZE;

    return true;
}

// ==================== 6. 队尾删除 ====================

bool popBack(Deque& Q, int& x) {
    if (isEmpty(Q)) {
        return false;
    }

    // rear指向队尾的下一位置
    // 因此先向前移动rear，再取出元素
    Q.rear = (Q.rear - 1 + MAXSIZE) % MAXSIZE;
    x = Q.data[Q.rear];

    return true;
}

// ==================== 7. 获取队头 ====================

bool getFront(const Deque& Q, int& x) {
    if (isEmpty(Q)) {
        return false;
    }

    x = Q.data[Q.front];

    return true;
}

// ==================== 8. 获取队尾 ====================

bool getBack(const Deque& Q, int& x) {
    if (isEmpty(Q)) {
        return false;
    }

    // 队尾元素位于rear的前一个位置
    int i = (Q.rear - 1 + MAXSIZE) % MAXSIZE;
    x = Q.data[i];

    return true;
}

// ==================== 9. 获取长度 ====================

int size(const Deque& Q) {
    return (Q.rear - Q.front + MAXSIZE) % MAXSIZE;
}

// ==================== 10. 清空队列 ====================

void clear(Deque& Q) {
    Q.front = Q.rear = 0;
}

// ==================== 11. 遍历队列 ====================

void print(const Deque& Q) {
    for (int i = Q.front; i != Q.rear;
         i = (i + 1) % MAXSIZE) {

        cout << Q.data[i] << " ";
    }

    cout << endl;
}

// ==================== 12. 测试程序 ====================

int main() {
    Deque Q;

    pushBack(Q, 10);
    pushBack(Q, 20);
    pushFront(Q, 5);
    pushBack(Q, 30);

    cout << "当前队列：";
    print(Q);

    int x;

    if (getFront(Q, x)) {
        cout << "队头元素：" << x << endl;
    }

    if (getBack(Q, x)) {
        cout << "队尾元素：" << x << endl;
    }

    if (popFront(Q, x)) {
        cout << "队头删除：" << x << endl;
    }

    if (popBack(Q, x)) {
        cout << "队尾删除：" << x << endl;
    }

    cout << "删除后：";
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
 * 当前队列：5 10 20 30
 * 队头元素：5
 * 队尾元素：30
 * 队头删除：5
 * 队尾删除：30
 * 删除后：10 20
 * 队列长度：2
 * 是否为空：true
 *
 * 时间复杂度：
 *
 * 队头插入： O(1)
 * 队尾插入： O(1)
 * 队头删除： O(1)
 * 队尾删除： O(1)
 * 获取队头： O(1)
 * 获取队尾： O(1)
 * 获取长度： O(1)
 * 判空判满： O(1)
 * 清空：     O(1)
 * 遍历：     O(n)
 *
 * 常见易错点：
 *
 * 1. 队头插入时先移动front，再存入元素。
 * 2. 队尾插入时先存入元素，再移动rear。
 * 3. 队头删除时先取出元素，再移动front。
 * 4. 队尾删除时先移动rear，再取出元素。
 * 5. 向前移动时需要加MAXSIZE再取模。
 * 6. rear指向队尾元素的下一个位置。
 * 7. getBack不能修改rear。
 */
//实际刷题时直接使用 deque
// #include <deque>
// using namespace std;

// deque<int> dq;

// dq.push_back(10);   // 队尾插入
// dq.push_back(20);
// dq.push_front(5);   // 队头插入

// // 当前队列：5 10 20

// dq.front();        // 获取队头：5
// dq.back();         // 获取队尾：20

// dq.pop_front();    // 删除队头
// dq.pop_back();     // 删除队尾

// dq.size();         // 元素数量
// dq.empty();        // 判空