
#include <iostream>
using namespace std;

/*
 * 数据结构：优先级队列（Priority Queue）
 * 存储方式：有序数组
 * 数值越小，优先级越高
 */

const int MAXSIZE = 100;

// ==================== 1. 队列定义 ====================

struct PriorityQueue {
    int data[MAXSIZE];
    int count = 0;
};

// ==================== 2. 判空与判满 ====================

bool isEmpty(const PriorityQueue& Q) {
    return Q.count == 0;
}

bool isFull(const PriorityQueue& Q) {
    return Q.count == MAXSIZE;
}

// ==================== 3. 进队 ====================

// 插入新元素，并保持数组升序
bool enqueue(PriorityQueue& Q, int x) {
    if (isFull(Q)) {
        return false;
    }

    int j = Q.count - 1;

    // 将比x大的元素依次向后移动
    while (j >= 0 && Q.data[j] > x) {
        Q.data[j + 1] = Q.data[j];
        j--;
    }

    Q.data[j + 1] = x;
    Q.count++;

    return true;
}

// ==================== 4. 出队 ====================

// 删除优先级最高的元素，即最小元素
bool dequeue(PriorityQueue& Q, int& x) {
    if (isEmpty(Q)) {
        return false;
    }

    x = Q.data[0];

    // 将剩余元素向前移动
    for (int i = 1; i < Q.count; i++) {
        Q.data[i - 1] = Q.data[i];
    }

    Q.count--;

    return true;
}

// ==================== 5. 获取队头 ====================

bool getFront(const PriorityQueue& Q, int& x) {
    if (isEmpty(Q)) {
        return false;
    }

    x = Q.data[0];

    return true;
}

// ==================== 6. 获取长度 ====================

int size(const PriorityQueue& Q) {
    return Q.count;
}

// ==================== 7. 清空队列 ====================

void clear(PriorityQueue& Q) {
    Q.count = 0;
}

// ==================== 8. 遍历队列 ====================

void print(const PriorityQueue& Q) {
    for (int i = 0; i < Q.count; i++) {
        cout << Q.data[i] << " ";
    }

    cout << endl;
}

// ==================== 9. 测试程序 ====================

int main() {
    PriorityQueue Q;

    enqueue(Q, 30);
    enqueue(Q, 10);
    enqueue(Q, 40);
    enqueue(Q, 20);

    cout << "当前队列：";
    print(Q);

    int x;

    if (getFront(Q, x)) {
        cout << "队头元素：" << x << endl;
    }

    if (dequeue(Q, x)) {
        cout << "出队元素：" << x << endl;
    }

    cout << "出队后：";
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
 * 当前队列：10 20 30 40
 * 队头元素：10
 * 出队元素：10
 * 出队后：20 30 40
 * 队列长度：3
 * 是否为空：true
 *
 * 最坏时间复杂度：
 *
 * 进队：     O(n)
 * 出队：     O(n)
 * 获取队头： O(1)
 * 获取长度： O(1)
 * 判空判满： O(1)
 * 清空：     O(1)
 * 遍历：     O(n)
 *
 * 常见易错点：
 *
 * 1. 数值越小，优先级越高。
 * 2. 插入后必须保持数组有序。
 * 3. 插入位置为j+1，而不是j。
 * 4. 出队时需要移动剩余元素。
 * 5. 进队前判满，出队前判空。
 */

//  默认大根堆
// #include <queue>
// using namespace std;

// priority_queue<int> pq;

// pq.push(30);
// pq.push(10);
// pq.push(40);

// pq.top();  // 40
// pq.pop();  // 删除40
// pq.top();  // 30

// 小根堆
// #include <queue>
// #include <vector>
// #include <functional>
// using namespace std;

// priority_queue<int, vector<int>, greater<int>> pq;比较重要！！！！！

// pq.push(30);
// pq.push(10);
// pq.push(40);

// pq.top();  // 10
// pq.pop();  // 删除10
// pq.top();  // 30