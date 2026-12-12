
#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

/*
 * 算法模板：表达式转换与求值
 * Expression Conversion and Evaluation
 *
 * 1. 中缀表达式转后缀表达式
 * 2. 后缀表达式求值
 * 3. 前缀表达式求值
 * 4. 双栈法直接计算中缀表达式
 *
 * 支持四则运算和圆括号。
 * 求值时操作数必须为单个数字。
 * 假设表达式合法、除数非零且运算不溢出。
 */

// ==================== 1. 运算符优先级 ====================

int priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;

    return 0;
}

// ==================== 2. 四则运算 ====================

int calculate(int a, int b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
    }

    return 0;
}

// ==================== 3. 中缀转后缀 ====================

// 运算符栈的作用：
// 1. 保存左括号，划分运算范围。
// 2. 暂存尚不能输出的运算符。
string infixToPostfix(const string& s) {
    stack<char> st;
    string result;

    for (char c : s) {
        if (isspace(c)) continue;

        // 情况一：操作数直接输出
        if (isalnum(c)) {
            result += c;
        }

        // 情况二：左括号直接进栈
        else if (c == '(') {
            st.push(c);
        }

        // 情况三：右括号
        else if (c == ')') {
            // 输出括号内部的运算符
            while (!st.empty() && st.top() != '(') {
                result += st.top();
                st.pop();
            }

            st.pop();  // 丢弃左括号
        }

        // 情况四：普通运算符
        else {
            // 栈顶优先级更高或相等，先出栈
            // 注意不能跨越左括号
            while (!st.empty() && st.top() != '(' &&
                   priority(st.top()) >= priority(c)) {

                result += st.top();
                st.pop();
            }

            st.push(c);
        }
    }

    // 输出栈中剩余的运算符
    while (!st.empty()) {
        result += st.top();
        st.pop();
    }

    return result;
}

// ==================== 4. 后缀表达式求值 ====================

// 从左向右扫描
// 先弹出右操作数b，再弹出左操作数a
int evalPostfix(const string& s) {
    stack<int> st;

    for (char c : s) {
        if (isspace(c)) continue;

        // 操作数直接进栈
        if (isdigit(c)) {
            st.push(c - '0');
        }

        // 运算符：弹出两个操作数进行计算
        else {
            int b = st.top();  // 右操作数
            st.pop();

            int a = st.top();  // 左操作数
            st.pop();

            st.push(calculate(a, b, c));
        }
    }

    return st.top();
}

// ==================== 5. 前缀表达式求值 ====================

// 从右向左扫描
// 先弹出左操作数a，再弹出右操作数b
int evalPrefix(const string& s) {
    stack<int> st;

    for (int i = static_cast<int>(s.size()) - 1;
         i >= 0; i--) {

        char c = s[i];

        if (isspace(c)) continue;

        // 操作数直接进栈
        if (isdigit(c)) {
            st.push(c - '0');
        }

        // 运算符：弹出两个操作数进行计算
        else {
            int a = st.top();  // 左操作数
            st.pop();

            int b = st.top();  // 右操作数
            st.pop();

            st.push(calculate(a, b, c));
        }
    }

    return st.top();
}

// ==================== 6. 双栈法辅助函数 ====================

// 从操作数栈弹出两个操作数
// 从运算符栈弹出一个运算符
// 将计算结果重新压入操作数栈
void calcTop(stack<int>& nums, stack<char>& ops) {
    int b = nums.top();
    nums.pop();

    int a = nums.top();
    nums.pop();

    char op = ops.top();
    ops.pop();

    nums.push(calculate(a, b, op));
}

// ==================== 7. 中缀表达式直接求值 ====================

// 核心框架与中缀转后缀相同
// 区别：运算符出栈时直接执行运算
int evalInfix(const string& s) {
    stack<int> nums;  // 操作数栈 OPND
    stack<char> ops; // 运算符栈 OPTR

    for (char c : s) {
        if (isspace(c)) continue;

        // 情况一：操作数进栈
        if (isdigit(c)) {
            nums.push(c - '0');
        }

        // 情况二：左括号直接进栈
        else if (c == '(') {
            ops.push(c);
        }

        // 情况三：计算括号内部的表达式
        else if (c == ')') {
            while (!ops.empty() && ops.top() != '(') {
                calcTop(nums, ops);
            }

            ops.pop();  // 丢弃左括号
        }

        // 情况四：普通运算符
        else {
            // 优先计算优先级更高或相等的运算符
            while (!ops.empty() && ops.top() != '(' &&
                   priority(ops.top()) >= priority(c)) {

                calcTop(nums, ops);
            }

            ops.push(c);
        }
    }

    // 执行栈中剩余运算符
    while (!ops.empty()) {
        calcTop(nums, ops);
    }

    return nums.top();
}

// ==================== 8. 测试程序 ====================

int main() {
    string infix = "3+4*(5-2)";
    string prefix = "+3*4-52";

    // 中缀转后缀
    string postfix = infixToPostfix(infix);

    cout << "中缀表达式：" << infix << endl;
    cout << "前缀表达式：" << prefix << endl;
    cout << "后缀表达式：" << postfix << endl;

    // 三种表达式求值
    cout << "后缀求值：" << evalPostfix(postfix) << endl;
    cout << "前缀求值：" << evalPrefix(prefix) << endl;
    cout << "中缀求值：" << evalInfix(infix) << endl;

    return 0;
}

/*
 * ==================== 预期输出 ====================
 *
 * 中缀表达式：3+4*(5-2)
 * 前缀表达式：+3*4-52
 * 后缀表达式：3452-*+
 * 后缀求值：15
 * 前缀求值：15
 * 中缀求值：15
 *
 *
 * ==================== 复杂度分析 ====================
 *
 * 中缀转后缀：O(n)
 * 后缀求值：  O(n)
 * 前缀求值：  O(n)
 * 中缀求值：  O(n)
 *
 * 四个算法的辅助空间复杂度均为O(n)。
 *
 *
 * ==================== 常见易错点 ====================
 *
 * 1. 运算符栈用于保存左括号和尚未处理的运算符。
 * 2. 乘除的优先级高于加减。
 * 3. 四则运算优先级相同时，从左向右计算。
 * 4. 比较优先级时使用>=，而不是>。
 * 5. 连续出栈使用while，而不是if。
 * 6. 运算符不能跨越左括号出栈。
 * 7. 左右括号均不出现在后缀表达式中。
 * 8. 扫描结束后不能遗漏剩余运算符。
 *
 * 9. 后缀求值：从左向右扫描，先弹b，再弹a。
 * 10. 前缀求值：从右向左扫描，先弹a，再弹b。
 * 11. 无论前缀还是后缀，最终都是计算a op b。
 *
 * 12. pop()不返回元素，需要先top()再pop()。
 * 13. 本模板不支持多位数、小数、一元负号和幂运算。
 * 14. 除法采用C++整数除法。
 * 15. 本模板假设输入合法，不负责语法检查。
 */
