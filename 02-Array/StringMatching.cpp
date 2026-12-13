
#include <iostream>
#include <string>
#include <vector>
using namespace std;

/*
 * 字符串模式匹配
 *
 * 1. BF暴力匹配
 * 2. next数组计算
 * 3. KMP模式匹配
 *
 * 采用课件next[0] = -1的定义。
 * 匹配成功返回起始下标，失败返回-1。
 */

// ==================== 1. BF算法 ====================

int BF(const string& T, const string& P) {
    int n = T.size();
    int m = P.size();

    if (m == 0) {
        return 0;
    }

    // 枚举主串中所有可能的起始位置
    for (int i = 0; i <= n - m; i++) {
        int j;

        for (j = 0; j < m; j++) {
            if (T[i + j] != P[j]) {
                break;
            }
        }

        // 所有字符均匹配成功
        if (j == m) {
            return i;
        }
    }

    return -1;
}

// ==================== 2. 计算next数组 ====================

vector<int> getNext(const string& P) {
    int m = P.size();
    vector<int> next(m);

    if (m == 0) {
        return next;
    }

    int j = 0;
    int k = -1;

    next[0] = -1;

    while (j < m - 1) {
        // 前后缀能够继续延伸
        if (k == -1 || P[j] == P[k]) {
            j++;
            k++;

            next[j] = k;

        } else {
            // 尝试更短的相等前后缀
            k = next[k];
        }
    }

    return next;
}

// ==================== 3. KMP算法 ====================

int KMP(const string& T, const string& P) {
    int n = T.size();
    int m = P.size();

    if (m == 0) {
        return 0;
    }

    vector<int> next = getNext(P);

    int i = 0;  // 主串指针
    int j = 0;  // 模式串指针

    while (i < n && j < m) {
        // 匹配成功，或者模式串需要从头开始
        if (j == -1 || T[i] == P[j]) {
            i++;
            j++;

        } else {
            // 失配时只移动模式串指针
            j = next[j];
        }
    }

    // 模式串已全部匹配
    if (j == m) {
        return i - j;
    }

    return -1;
}

// ==================== 4. 测试程序 ====================

int main() {
    string T = "abababc";
    string P = "ababc";

    cout << "主串：" << T << endl;
    cout << "模式串：" << P << endl;

    cout << "next数组：";

    vector<int> next = getNext(P);

    for (int x : next) {
        cout << x << " ";
    }

    cout << endl;

    cout << "BF匹配结果：" << BF(T, P) << endl;
    cout << "KMP匹配结果：" << KMP(T, P) << endl;

    // 测试不存在的模式串
    cout << "匹配失败测试：" << KMP(T, "xyz") << endl;

    return 0;
}

/*
 * 预期输出：
 *
 * 主串：abababc
 * 模式串：ababc
 * next数组：-1 0 0 1 2
 * BF匹配结果：2
 * KMP匹配结果：2
 * 匹配失败测试：-1
 *
 * 复杂度分析：
 *
 * BF时间复杂度：O(n*m)
 * BF辅助空间：O(1)
 * getNext时间复杂度：O(m)
 * KMP总时间复杂度：O(n+m)
 * KMP辅助空间：O(m)
 *
 * 常见易错点：
 *
 * 1. next[0]初始化为-1。
 * 2. next[j]不包含P[j]本身。
 * 3. 失配时主串指针i不回退。
 * 4. j==-1必须写在||左边。
 * 5. 计算next时注意j<m-1。
 * 6. 匹配成功返回i-j。
 * 7. 提前处理空模式串。
 */
