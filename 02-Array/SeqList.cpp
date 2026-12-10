#include <iostream>
using namespace std;

/*
 * 数据结构：顺序表（Sequential List）
 *
 * 存储方式：一维数组
 * 主要特点：支持随机访问，插入和删除需要移动元素
 *
 * 注意：
 * 逻辑位置从1开始，数组下标从0开始。
 * last表示最后一个有效元素的下标。
 */

const int MAX_SIZE = 100;

struct SeqList {
    int data[MAX_SIZE];
    int last = -1;
};

int length(const SeqList& L){
    return L.last + 1;
}

bool isEmpty(const SeqList& L){
    return L.last == -1;
}

bool isFull(const SeqList& L){
    return L.last == MAX_SIZE - 1;
}

bool getData (const SeqList& L, int i, int& x){
    if(i < 1 || i > length(L)){
        return false;
    }
    x = L.data[i-1];
    return true;
}

int search(const SeqList& L, int x){
    for(int i = 0; i <= L.last; i++){
        if(L.data[i]==x){
            return i + 1;
        }
    }
    return 0;
}

bool insert(SeqList& L, int i, int x){
    if(isFull(L) || i < 1 || i > length(L) + 1){
        return false;
    }
    for(int j = L.last; j>= i-1; j--){
        L.data[j+1] = L.data[j];
    }
    L.data[i-1] = x;
    L.last++;
    return true;
}

bool remove(SeqList& L, int i, int& x){
    if(isEmpty(L) || i < 1 || i > length(L)){
        return false;
    }
    x = L.data[i-1];//不懂
    for(int j = i; j<=L.last; j++){
        L.data[j-1] = L.data[j];
    }
    L.last--;
    return true;
}

bool setData(SeqList& L, int i, int x){
    if(i < 1 || i > length(L)){
        return false;
    }
    L.data[i-1] = x;
    return true;
}

void print(const SeqList& L){
    for(int i = 0; i <= L.last; i++){
        cout << L.data[i] << " ";
    }
    cout << endl;
}

// ==================== 9. 测试程序 ====================

int main() {
    SeqList L;

    // 测试尾部插入
    insert(L, 1, 10);
    insert(L, 2, 20);
    insert(L, 3, 30);

    cout << "初始顺序表：";
    print(L);

    // 测试中间插入
    insert(L, 2, 15);

    cout << "插入后：";
    print(L);

    // 测试删除
    int x;
    if (remove(L, 3, x)) {
        cout << "被删除的元素：" << x << endl;
    }

    cout << "删除后：";
    print(L);

    // 测试按值查找
    cout << "元素30的位置：" << search(L, 30) << endl;

    // 测试按位置查找
    if (getData(L, 2, x)) {
        cout << "第2个元素：" << x << endl;
    }

    // 测试修改
    setData(L, 2, 99);

    cout << "修改后：";
    print(L);

    cout << "当前长度：" << length(L) << endl;

    return 0;
}

/*
 * 预期测试输出：
 *
 * 初始顺序表：10 20 30
 * 插入后：10 15 20 30
 * 被删除的元素：20
 * 删除后：10 15 30
 * 元素30的位置：3
 * 第2个元素：15
 * 修改后：10 99 30
 * 当前长度：3
 *
 * 时间复杂度：
 *
 * 按位置查找：O(1)
 * 按值查找：  O(n)
 * 插入元素：  O(n)
 * 删除元素：  O(n)
 * 修改元素：  O(1)
 * 遍历元素：  O(n)
 *
 * 以上为最坏情况下的时间复杂度。
 * 各基本操作的辅助空间复杂度均为O(1)。
 *
 * 重要公式（等概率条件下）：
 *
 * 1. 查找成功的平均比较次数：(n + 1) / 2
 * 2. 查找失败的比较次数：n
 * 3. 插入第i个位置的移动次数：n - i + 1
 * 4. 删除第i个元素的移动次数：n - i
 * 5. 插入平均移动次数：n / 2
 * 6. 删除平均移动次数：(n - 1) / 2
 *
 * 常见易错点：
 *
 * 1. last是最后一个元素的下标，不是长度。
 * 2. 空表的last为-1。
 * 3. 第i个元素对应数组下标i-1。
 * 4. 插入时必须从后向前移动元素。
 * 5. 删除时必须从前向后移动元素。
 * 6. 插入位置的合法范围是[1, n+1]。
 * 7. 删除位置的合法范围是[1, n]。
 * 8. 插入或删除后不要忘记更新last。
 * 9. 修改顺序表时必须使用引用传参。
 * 10. 删除元素后不需要清零原来的表尾。
 */