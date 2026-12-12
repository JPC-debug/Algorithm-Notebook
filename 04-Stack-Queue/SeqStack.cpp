
#include <iostream>
using namespace std;

/*
 * 数据结构：顺序栈（Sequential Stack）
 * 特点：后进先出（LIFO）
 */

const int MAXSIZE = 100;

// ==================== 1. 栈的定义 ====================

struct SeqStack {
    int data[MAXSIZE];
    int top = -1;
};

// ==================== 2. 判空与判满 ====================

bool isEmpty(const SeqStack& S) {
    return S.top == -1;
}

bool isFull(const SeqStack& S) {
    return S.top == MAXSIZE - 1;
}

// ==================== 3. 进栈 ====================

// 先移动栈顶指针，再存入元素
bool push(SeqStack& S, int x) {
    if (isFull(S)) {
        return false;
    }

    S.data[++S.top] = x;

    return true;
}

// ==================== 4. 出栈 ====================

// 通过引用x返回被删除的栈顶元素
bool pop(SeqStack& S, int& x) {
    if (isEmpty(S)) {
        return false;
    }

    x = S.data[S.top--];

    return true;
}

// ==================== 5. 获取栈顶元素 ====================

// 只读取，不删除
bool getTop(const SeqStack& S, int& x) {
    if (isEmpty(S)) {
        return false;
    }

    x = S.data[S.top];

    return true;
}

// ==================== 6. 获取栈长度 ====================

int size(const SeqStack& S) {
    return S.top + 1;
}

// ==================== 7. 清空栈 ====================

void clear(SeqStack& S) {
    S.top = -1;
}

// ==================== 8. 遍历栈 ====================

// 从栈顶向栈底输出
void print(const SeqStack& S) {
    for (int i = S.top; i >= 0; i--) {
        cout << S.data[i] << " ";
    }

    cout << endl;
}

// ==================== 9. 测试程序 ====================

int main() {
    SeqStack S;

    push(S, 10);
    push(S, 20);
    push(S, 30);

    cout << "当前栈：";
    print(S);

    int x;

    if (getTop(S, x)) {
        cout << "栈顶元素：" << x << endl;
    }

    if (pop(S, x)) {
        cout << "出栈元素：" << x << endl;
    }

    cout << "出栈后：";
    print(S);

    cout << "栈的长度：" << size(S) << endl;

    clear(S);

    cout << "是否为空：" << boolalpha
         << isEmpty(S) << endl;

    return 0;
}

/*
 * 预期输出：
 *
 * 当前栈：30 20 10
 * 栈顶元素：30
 * 出栈元素：30
 * 出栈后：20 10
 * 栈的长度：2
 * 是否为空：true
 *
 * 时间复杂度：
 *
 * 进栈：     O(1)
 * 出栈：     O(1)
 * 获取栈顶： O(1)
 * 判空判满： O(1)
 * 获取长度： O(1)
 * 清空栈：   O(1)
 * 遍历：     O(n)
 *
 * 常见易错点：
 *
 * 1. top初始化为-1，而不是0。
 * 2. 进栈前判断栈满。
 * 3. 出栈前判断栈空。
 * 4. getTop不能修改top。
 * 5. 元素个数为top+1。
 * 6. 清空栈不需要逐个删除数组元素。
 */
