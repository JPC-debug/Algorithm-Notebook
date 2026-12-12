#include <iostream>
#include <stack>
using namespace std;

/*
 * 汉诺塔：递归与非递归实现
 * from：起始柱，aux：辅助柱，to：目标柱
 * 两种算法时间复杂度 O(2^n)，辅助空间 O(n)
 */

// 1. 递归实现
void hanoiRecursive(int n, char from, char aux, char to) {
    if (n <= 0) return;

    // 将 n-1 个小圆盘移到辅助柱
    hanoiRecursive(n - 1, from, to, aux);

    // 将当前最大圆盘移到目标柱
    cout << from << " -> " << to << endl;

    // 将 n-1 个小圆盘从辅助柱移到目标柱
    hanoiRecursive(n - 1, aux, from, to);
}

// 2. 非递归实现：保存尚未执行输出的递归层
struct Frame {
    int n;
    char from, aux, to;
};

void hanoiIterative(int n, char from, char aux, char to) {
    stack<Frame> st;
    Frame h = {n, from, aux, to};

    while (true) {
        // 模拟第一次递归调用，保存当前层参数
        while (h.n > 0) {
            st.push(h);
            h = {h.n - 1, h.from, h.to, h.aux};
        }

        if (st.empty()) break;

        // 模拟递归返回，恢复之前保存的参数
        h = st.top();
        st.pop();

        cout << h.from << " -> " << h.to << endl;

        // 第二次递归是尾调用，无需再次保存旧任务
        h = {h.n - 1, h.aux, h.from, h.to};
    }
}

// 3. 测试程序
int main() {
    int n;
    if (!(cin >> n) || n < 0) return 0;

    cout << "递归版本：\n";
    hanoiRecursive(n, 'A', 'B', 'C');

    cout << "非递归版本：\n";
    hanoiIterative(n, 'A', 'B', 'C');
}

/*
 * 易错点：
 * 1. from、aux、to 是柱子的角色，不是固定柱名。
 * 2. st.push(h) 保存结构体副本，修改 h 不影响栈中记录。
 * 3. 第二次递归完成后没有其他操作，因此不需要保存旧任务。
 * 4. n=0 时不移动圆盘；n 个圆盘最少移动 2^n-1 次。
 */
