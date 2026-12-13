
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

/*
 * 特殊矩阵的压缩存储
 *
 * 1. 对称矩阵：下三角存储
 * 2. 对称矩阵：上三角存储
 * 3. 三对角矩阵
 *
 * 所有下标均从0开始，假设输入下标合法。
 */

// ==================== 1. 下三角压缩 ====================

// 返回对称矩阵A[i][j]的压缩下标
int lowerIndex(int i, int j) {
    if (i < j) {
        swap(i, j);
    }

    return i * (i + 1) / 2 + j;
}

// ==================== 2. 上三角压缩 ====================

int upperIndex(int i, int j, int n) {
    if (i > j) {
        swap(i, j);
    }

    return i * (2 * n - i - 1) / 2 + j;
}

// ==================== 3. 三对角矩阵 ====================

// 不在三条对角线上时，返回-1
int tridiagonalIndex(int i, int j) {
    if (abs(i - j) > 1) {
        return -1;
    }

    return 2 * i + j;
}

// 获取三对角矩阵中的元素
int getTridiagonal(const vector<int>& B, int i, int j) {
    int k = tridiagonalIndex(i, j);

    // 未存储的元素均为0
    if (k == -1) {
        return 0;
    }

    return B[k];
}

// ==================== 4. 测试程序 ====================

int main() {
    int n = 4;

    // 四阶对称矩阵的下三角压缩数组
    vector<int> lower = {
        1,
        2, 5,
        3, 6, 8,
        4, 7, 9, 10
    };

    cout << "下三角压缩还原：" << endl;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << lower[lowerIndex(i, j)] << " ";
        }

        cout << endl;
    }

    // 同一对称矩阵的上三角压缩数组
    vector<int> upper = {
        1, 2, 3, 4,
        5, 6, 7,
        8, 9,
        10
    };

    cout << "\n上三角压缩还原：" << endl;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << upper[upperIndex(i, j, n)] << " ";
        }

        cout << endl;
    }

    // 四阶三对角矩阵，共3n-2=10个存储位置
    vector<int> tri = {
        1, 2,
        3, 4, 5,
        6, 7, 8,
        9, 10
    };

    cout << "\n三对角矩阵还原：" << endl;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << getTridiagonal(tri, i, j) << " ";
        }

        cout << endl;
    }

    return 0;
}

/*
 * 复杂度分析：
 *
 * 对称矩阵存储空间：n(n+1)/2
 * 三对角矩阵存储空间：3n-2
 * 单个元素下标计算：O(1)
 * 单个元素访问：O(1)
 * 完整矩阵遍历：O(n^2)
 *
 * 易错点：
 *
 * 1. 所有公式均针对从0开始的下标。
 * 2. 对称矩阵可以交换行列下标。
 * 3. 三角矩阵不能随意交换行列下标。
 * 4. 三对角矩阵需要先判断abs(i-j)<=1。
 * 5. 上三角和下三角的下标公式不同。
 */
