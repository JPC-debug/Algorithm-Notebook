
#include <iostream>
#include <vector>
using namespace std;

/*
 * 大根堆与小根堆
 *
 * 1. 向下调整 siftDown
 * 2. 向上调整 siftUp
 * 3. 自底向上建堆
 * 4. 插入元素
 * 5. 获取及删除堆顶
 */

class Heap {
private:
    vector<int> heap;

    // true表示小根堆，false表示大根堆
    bool isMin;

    // 判断a是否应该比b更靠近堆顶
    bool better(int a, int b) const {
        return isMin ? a < b : a > b;
    }

    // ==================== 向下调整 ====================

    // start为起始下标，m为最后一个有效下标
    void siftDown(int start, int m) {
        int i = start;
        int j = 2 * i + 1;

        int temp = heap[i];

        while (j <= m) {

            // 小根堆选择较小的孩子
            // 大根堆选择较大的孩子
            if (j < m && better(heap[j + 1], heap[j])) {
                j++;
            }

            // 当前元素已经满足堆的性质
            if (!better(heap[j], temp)) {
                break;
            }

            // 孩子向上移动，空穴向下移动
            heap[i] = heap[j];

            i = j;
            j = 2 * i + 1;
        }

        heap[i] = temp;
    }

    // ==================== 向上调整 ====================

    void siftUp(int start) {
        int j = start;
        int temp = heap[j];

        while (j > 0) {

            // 当前结点的双亲下标
            int i = (j - 1) / 2;

            // 不需要继续向上移动
            if (!better(temp, heap[i])) {
                break;
            }

            // 双亲向下移动
            heap[j] = heap[i];

            j = i;
        }

        heap[j] = temp;
    }

public:

    // ==================== 建立空堆 ====================

    explicit Heap(bool minHeap = true)
        : isMin(minHeap) {}

    // ==================== 根据数组建堆 ====================

    Heap(const vector<int>& arr, bool minHeap = true)
        : heap(arr), isMin(minHeap) {

        int n = static_cast<int>(heap.size());

        // 从最后一个非叶子结点开始向下调整
        for (int i = n / 2 - 1; i >= 0; i--) {
            siftDown(i, n - 1);
        }
    }

    // ==================== 判断堆空 ====================

    bool empty() const {
        return heap.empty();
    }

    // ==================== 获取堆大小 ====================

    int size() const {
        return static_cast<int>(heap.size());
    }

    // ==================== 获取堆顶 ====================

    // 只读取堆顶，不删除元素
    bool top(int& x) const {
        if (empty()) {
            return false;
        }

        x = heap[0];

        return true;
    }

    // ==================== 插入元素 ====================

    void insert(int x) {

        // 先加入数组末尾，保持完全二叉树结构
        heap.push_back(x);

        // 再通过向上调整恢复堆的性质
        siftUp(size() - 1);
    }

    // ==================== 删除堆顶 ====================

    bool removeTop(int& x) {
        if (empty()) {
            return false;
        }

        // 保存被删除的元素
        x = heap[0];

        // 最后一个元素补到根结点
        heap[0] = heap.back();

        heap.pop_back();

        // 堆非空时才需要向下调整
        if (!empty()) {
            siftDown(0, size() - 1);
        }

        return true;
    }

    // ==================== 打印堆 ====================

    // 按照数组存储顺序打印，不代表排序结果
    void print() const {
        for (int x : heap) {
            cout << x << ' ';
        }

        cout << '\n';
    }
};

// ==================== 测试程序 ====================

int main() {
    vector<int> arr = {
        53, 17, 78, 9, 23, 45, 65, 87
    };

    // 建立小根堆
    Heap minHeap(arr);

    cout << "建小根堆：";
    minHeap.print();

    // 插入元素
    minHeap.insert(11);

    cout << "插入11：";
    minHeap.print();

    // 删除堆顶
    int x;

    if (minHeap.removeTop(x)) {
        cout << "删除堆顶：" << x << '\n';
    }

    cout << "删除后：";
    minHeap.print();

    // 建立大根堆
    Heap maxHeap(arr, false);

    cout << "建大根堆：";
    maxHeap.print();

    // 不断删除堆顶，得到从大到小的序列
    cout << "大根堆依次出堆：";

    while (maxHeap.removeTop(x)) {
        cout << x << ' ';
    }

    cout << '\n';

    return 0;
}

/*
 * 复杂度分析：
 *
 * 获取堆顶：O(1)
 * 向上调整：O(log n)
 * 向下调整：O(log n)
 * 插入元素：均摊O(log n)
 * 删除堆顶：O(log n)
 * 自底向上建堆：O(n)
 * 堆的存储空间：O(n)
 *
 * 易错点：
 *
 * 1. 数组下标从0开始。
 * 2. 最后一个非叶子结点为n/2-1。
 * 3. 小根堆向下调整选择较小的孩子。
 * 4. 大根堆向下调整选择较大的孩子。
 * 5. 插入使用siftUp。
 * 6. 删除堆顶使用siftDown。
 * 7. 删除后需要判断堆是否为空。
 * 8. 堆的数组存储顺序并不是排序结果。
 */
// 大根堆，默认
// #include <queue>

// priority_queue<int> pq;

// pq.push(10);
// pq.push(30);
// pq.push(20);

// cout << pq.top();  // 30

// pq.pop();

// cout << pq.top();  // 20

// 小根堆
// #include <queue>
// #include <vector>
// #include <functional>

// priority_queue<int, vector<int>, greater<int>> pq;

// pq.push(10);
// pq.push(30);
// pq.push(20);

// cout << pq.top();  // 10

// pq.pop();

// cout << pq.top();  // 20