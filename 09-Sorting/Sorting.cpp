/*
 * 第9章：排序算法模板（C++17）
 * 默认升序排序，数组下标从0开始。
 * 编译模板：g++ -std=c++17 -c Sorting.cpp
 * 运行自测：g++ -std=c++17 -DSORTING_SELF_TEST Sorting.cpp -o sorting_test
 */
#include <algorithm>
#include <vector>
#include <queue>
#include <utility>
#include <stdexcept>
using namespace std;

// ==================== 1. 冒泡排序 ====================
// 从左向右冒泡，每趟将最大值移动到右端
void BubbleSort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        bool exchange = false;

        // 右端已有 i-1 个元素确定最终位置
        for (int j = 0; j < n - i; ++j) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                exchange = true;
            }
        }

        // 本趟没有交换，提前结束排序
        if (!exchange) break;
    }
}

// ==================== 2. 直接插入排序 ====================
// 将a[i]插入前面已经有序的区间[0, i-1]。
void InsertSort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int temp = a[i]; // 先保存待插入元素，避免被覆盖。
        int j = i - 1;

        // 从后向前移动比temp大的元素，保留相等元素原有顺序。
        while (j >= 0 && a[j] > temp) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = temp;
    }
}

// ==================== 3. 折半插入排序 ====================
// 二分查找插入位置，再统一移动元素。
void BinaryInsertSort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int temp = a[i];
        int low = 0, high = i - 1;

        // 查找第一个严格大于temp的位置，保证稳定性。
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (temp < a[mid])
                high = mid - 1;
            else
                low = mid + 1;
        }

        // low即插入下标，移动时必须从后向前。
        for (int j = i - 1; j >= low; --j)
            a[j + 1] = a[j];

        a[low] = temp;
    }
}

// ==================== 4. 希尔排序 ====================
// gap不断减半；每趟对间隔为gap的各个子序列进行插入排序。
void ShellSort(int a[], int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        // i逐个增加，确保所有分组都参与排序。
        for (int i = gap; i < n; ++i) {
            int temp = a[i];
            int j = i - gap;

            // j每次减gap，只在当前分组内部向前查找。
            while (j >= 0 && a[j] > temp) {
                a[j + gap] = a[j];
                j -= gap;
            }
            a[j + gap] = temp;
        }
    }
}

// ==================== 5. 快速排序 ====================
// 将[low, high]划分为：小于pivot | pivot | 大于等于pivot。
int Partition(int a[], int low, int high) {
    int pivot = a[low];
    int pivotpos = low;

    for (int i = low + 1; i <= high; ++i) {
        if (a[i] < pivot) {
            // 扩大左侧小元素区间。
            ++pivotpos;
            swap(a[pivotpos], a[i]);
        }
    }
    swap(a[low], a[pivotpos]);
    return pivotpos; // 返回基准元素的最终下标，而不是元素值。
}

// 递归排序闭区间[left, right]；调用QuickSort(a, 0, n-1)。
void QuickSort(int a[], int left, int right) {
    if (left >= right) return;

    int pos = Partition(a, left, right);
    QuickSort(a, left, pos - 1);
    QuickSort(a, pos + 1, right);
}

// 作业扩展：用队列保存待排序区间，不使用栈或递归。
void QuickSortNoStack(int a[], int n) {
    if (n <= 1) return;

    queue<pair<int, int>> q;
    q.push({0, n - 1});

    while (!q.empty()) {
        int left = q.front().first;
        int right = q.front().second;
        q.pop();

        int pos = Partition(a, left, right);
        // 基准已经就位，只将长度大于1的子区间入队。
        if (left < pos - 1) q.push({left, pos - 1});
        if (pos + 1 < right) q.push({pos + 1, right});
    }
}

// ==================== 6. 直接选择排序 ====================
// 每趟选择剩余区间中的最小元素，交换到下标i。
void SelectSort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int k = i; // 记录最小元素的下标，不是元素值。
        for (int j = i + 1; j < n; ++j) {
            if (a[j] < a[k]) k = j;
        }
        // 比较时不交换，每趟最多交换一次。
        if (k != i) swap(a[i], a[k]);
    }
}

// ==================== 7. 堆排序 ====================
// 最大堆向下调整。n为当前堆大小，i为调整起点。
void siftDown(int a[], int n, int i) {
    // i < n/2等价于当前节点存在左孩子。
    while (2*i + 1 < n) {
        int j = 2 * i + 1;

        // 存在右孩子且右孩子更大时，选择右孩子。
        if (j + 1 < n && a[j + 1] > a[j])
            ++j;

        if (a[i] >= a[j]) break;

        swap(a[i], a[j]);
        i = j; // 原父节点下移后，继续检查它的新位置。
    }
}

void HeapSort(int a[], int n) {
    // 从最后一个非叶子节点向上建堆，保证子树先满足堆性质。
    for (int i = n / 2 - 1; i >= 0; --i)
        siftDown(a, n, i);

    // 依次将最大堆堆顶放到末尾，缩小有效堆。
    for (int i = n - 1; i > 0; --i) {
        swap(a[0], a[i]);
        siftDown(a, i, 0);
    }
}

// ==================== 8. 归并排序 ====================
// 合并两个有序闭区间[left, mid]与[mid+1, right]。
void Merge(int a[], int temp[], int left, int mid, int right) {
    // 将待处理区间复制到辅助数组，避免原数据被覆盖。
    for (int k = left; k <= right; ++k)
        temp[k] = a[k];

    int i = left;     // 左区间读取下标
    int j = mid + 1;  // 右区间读取下标
    int k = left;     // 原数组写入下标

    while (i <= mid && j <= right) {
        // 相等时先取左边元素，保证稳定性。
        if (temp[i] <= temp[j])
            a[k++] = temp[i++];
        else
            a[k++] = temp[j++];
    }

    // 一个区间耗尽时，直接复制另一区间剩余元素。
    while (i <= mid) a[k++] = temp[i++];
    while (j <= right) a[k++] = temp[j++];
}

void MergeSort(int a[], int temp[], int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    MergeSort(a, temp, left, mid);
    MergeSort(a, temp, mid + 1, right);
    Merge(a, temp, left, mid, right);
}

// 便捷调用版本：只需传入数组与长度，内部一次性分配辅助数组.函数重载
void MergeSort(int a[], int n) {
    if (n <= 1) return;
    vector<int> temp(n);
    MergeSort(a, temp.data(), 0, n - 1);
}

// ==================== 9. 基数排序 ====================
// LSD（最低位优先）十进制基数排序，仅接受非负整数。
void RadixSort(vector<int>& a) {
    if (a.empty()) return;

    if (any_of(a.begin(), a.end(), [](int x) { return x < 0; }))
        throw invalid_argument("RadixSort requires nonnegative integers");

    int maxVal = *max_element(a.begin(), a.end());// 找到最大值，确定最高位数，需要头文件algorithm

    // long long避免处理INT_MAX时，place乘10出现int溢出。
    for (long long place = 1; maxVal / place > 0; place *= 10) {
        vector<vector<int>> bucket(10);

        // 分配：按当前位数字入桶，push_back保持先后顺序。
        for (int x : a) {
            int digit = (x / place) % 10;
            bucket[digit].push_back(x);
        }

        // 收集：按桶编号及桶内原顺序写回原数组。
        int k = 0;
        for (int i = 0; i < 10; ++i) {
            for (int x : bucket[i])
                a[k++] = x;
        }
    }
}

// ==================== 10. 桶排序（补充） ====================
// 将整数值域均匀映射到n个桶，再对桶内元素插入排序。
// 支持正数、负数及重复值；均匀分布时效率较高。
void BucketSort(vector<int>& a) {
    int n = static_cast<int>(a.size());
    if (n <= 1) return;

    int minVal = *min_element(a.begin(), a.end());
    int maxVal = *max_element(a.begin(), a.end());
    if (minVal == maxVal) return;

    // 使用long long防止整数值域计算溢出。
    long long range = static_cast<long long>(maxVal) - minVal + 1;
    vector<vector<int>> bucket(n);

    for (int x : a) {
        int index = static_cast<int>(
            (static_cast<long long>(x) - minVal) * n / range
        );
        bucket[index].push_back(x);
    }

    int k = 0;
    for (auto& b : bucket) {
        InsertSort(b.data(), static_cast<int>(b.size()));
        for (int x : b) a[k++] = x;
    }
}


// ==================== 三路划分（荷兰国旗算法） ====================
// 将数组按照基准值 pivot 划分为：小于、等于、大于三个区间。
// 时间复杂度：O(n)，空间复杂度：O(1)，不稳定。
void Partition3(int a[], int n, int pivot = 0) {
    int k = 0;      // 小于 pivot 的区间右边界（不包含）
    int j = 0;      // 当前待检查元素的下标
    int h = n - 1;  // 大于 pivot 的区间左边界（不包含）

    // [0, k-1]：小于 pivot
    // [k, j-1]：等于 pivot
    // [j, h]：尚未检查
    // [h+1, n-1]：大于 pivot

    while (j <= h) {
        if (a[j] < pivot) {
            // 扩大小于区间
            swap(a[j], a[k]);
            ++k;
            ++j;
        }
        else if (a[j] == pivot) {
            // 扩大等于区间
            ++j;
        }
        else {
            // 扩大大于区间
            swap(a[j], a[h]);
            --h;

            // 易错点：交换过来的元素尚未检查，不能执行 ++j。
        }
    }
}

// ==================== 可选自测 ====================
// 仅在定义SORTING_SELF_TEST时编译main，不影响日常复用。
#ifdef SORTING_SELF_TEST
#include <iostream>
#include <random>
#include <limits>

int main() {
    using Sorter = void (*)(int*, int);
    const vector<pair<const char*, Sorter>> sorters = {
        {"BubbleSort", BubbleSort},
        {"InsertSort", InsertSort},
        {"BinaryInsertSort", BinaryInsertSort},
        {"ShellSort", ShellSort},
        {"QuickSort", [](int* a, int n) { QuickSort(a, 0, n - 1); }},
        {"QuickSortNoStack", QuickSortNoStack},
        {"SelectSort", SelectSort},
        {"HeapSort", HeapSort},
        {"MergeSort", [](int* a, int n) { MergeSort(a, n); }}
    };

    vector<vector<int>> cases = {
        {}, {7}, {2, 1}, {21, 25, 49, 25, 16, 8},
        {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1}, {4, 4, 4, 4},
        {-8, 3, -8, 0, -1},
        {numeric_limits<int>::max(), numeric_limits<int>::min(), 0}
    };

    mt19937 rng(2026);
    uniform_int_distribution<int> value(-1000, 1000);
    for (int t = 0; t < 200; ++t) {
        vector<int> a(rng() % 251);
        for (int& x : a) x = value(rng);
        cases.push_back(a);
    }

    size_t passed = 0;
    for (const auto& input : cases) {
        auto expected = input;
        sort(expected.begin(), expected.end());

        for (const auto& entry : sorters) {
            auto a = input;
            entry.second(a.data(), static_cast<int>(a.size()));
            if (a != expected) {
                cerr << "FAILED: " << entry.first << '\n';
                return 1;
            }
            ++passed;
        }

        auto bucket = input;
        BucketSort(bucket);
        if (bucket != expected) {
            cerr << "FAILED: BucketSort\n";
            return 1;
        }
        ++passed;

        // 基数排序使用与其他算法数量相同的非负测试样本。
        auto radix = input;
        for (int& x : radix)
            if (x < 0) x = -(x + 1);
        auto radixExpected = radix;
        sort(radixExpected.begin(), radixExpected.end());
        RadixSort(radix);
        if (radix != radixExpected) {
            cerr << "FAILED: RadixSort\n";
            return 1;
        }
        ++passed;
    }

    cout << "PASS: " << passed << " sorting checks\n";
    return 0;
}
#endif