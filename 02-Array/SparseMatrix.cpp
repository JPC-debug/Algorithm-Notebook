
#include <iostream>
#include <vector>
#include <utility>
#include <stdexcept>
using namespace std;

/*
 * 稀疏矩阵：三元组表实现
 * 所有下标从0开始。
 * 三元组按行号、列号升序存储。
 */

// ==================== 1. 结构定义 ====================

struct Triple {
    int row;
    int col;
    int value;
};

struct SparseMatrix {
    int rows;
    int cols;
    vector<Triple> data;
};

// ==================== 2. 矩阵压缩 ====================

SparseMatrix compress(const vector<vector<int>>& A) {
    SparseMatrix S;

    S.rows = A.size();
    S.cols = A.empty() ? 0 : A[0].size();

    for (int i = 0; i < S.rows; i++) {
        for (int j = 0; j < S.cols; j++) {
            // 只存储非零元素
            if (A[i][j] != 0) {
                S.data.push_back({i, j, A[i][j]});
            }
        }
    }

    return S;
}

// ==================== 3. 普通转置 ====================

SparseMatrix transpose(const SparseMatrix& A) {
    SparseMatrix B;

    B.rows = A.cols;
    B.cols = A.rows;

    // 按原矩阵的列号依次处理
    for (int k = 0; k < A.cols; k++) {
        for (const Triple& e : A.data) {
            if (e.col == k) {
                B.data.push_back({
                    e.col, e.row, e.value
                });
            }
        }
    }

    return B;
}

// ==================== 4. 快速转置 ====================

SparseMatrix fastTranspose(const SparseMatrix& A) {
    SparseMatrix B;

    B.rows = A.cols;
    B.cols = A.rows;

    int t = A.data.size();

    // 必须提前分配空间，才能使用下标赋值
    B.data.resize(t);

    vector<int> rowSize(A.cols, 0);
    vector<int> rowStart(A.cols, 0);

    // 统计转置后各行的非零元素个数
    for (const Triple& e : A.data) {
        rowSize[e.col]++;
    }

    // 通过前缀和计算各行的起始位置
    for (int i = 1; i < A.cols; i++) {
        rowStart[i] = rowStart[i - 1] + rowSize[i - 1];
    }

    // 直接将元素放入正确位置
    for (const Triple& e : A.data) {
        int k = rowStart[e.col];

        B.data[k] = {e.col, e.row, e.value};

        // 更新该行下一个可存储的位置
        rowStart[e.col]++;
    }

    return B;
}

// ==================== 5. 矩阵加法 ====================

SparseMatrix add(const SparseMatrix& A,
                 const SparseMatrix& B) {
    if (A.rows != B.rows || A.cols != B.cols) {
        throw invalid_argument("矩阵尺寸不一致");
    }

    SparseMatrix C;
    C.rows = A.rows;
    C.cols = A.cols;

    int i = 0, j = 0;
    int n = A.data.size();
    int m = B.data.size();

    // 类似两个有序序列的归并
    while (i < n && j < m) {
        const Triple& a = A.data[i];
        const Triple& b = B.data[j];

        // pair优先比较行号，行号相同再比较列号
        pair<int, int> p1 = {a.row, a.col};
        pair<int, int> p2 = {b.row, b.col};

        if (p1 < p2) {
            C.data.push_back(a);
            i++;

        } else if (p1 > p2) {
            C.data.push_back(b);
            j++;

        } else {
            // 两个非零元素位于同一位置
            int sum = a.value + b.value;

            // 相加结果为0时不存储
            if (sum != 0) {
                C.data.push_back({
                    a.row, a.col, sum
                });
            }

            i++;
            j++;
        }
    }

    // 将剩余元素加入结果矩阵
    while (i < n) {
        C.data.push_back(A.data[i++]);
    }

    while (j < m) {
        C.data.push_back(B.data[j++]);
    }

    return C;
}

// ==================== 6. 输出三元组表 ====================

void printTriples(const SparseMatrix& A) {
    cout << "行数：" << A.rows << endl;
    cout << "列数：" << A.cols << endl;
    cout << "非零元素个数：" << A.data.size() << endl;

    for (const Triple& e : A.data) {
        cout << "(" << e.row << ", "
             << e.col << ", "
             << e.value << ")" << endl;
    }
}

// ==================== 7. 还原矩阵并输出 ====================

void printMatrix(const SparseMatrix& A) {
    vector<vector<int>> M(
        A.rows, vector<int>(A.cols, 0)
    );

    for (const Triple& e : A.data) {
        M[e.row][e.col] = e.value;
    }

    for (const auto& row : M) {
        for (int x : row) {
            cout << x << " ";
        }

        cout << endl;
    }
}

// ==================== 8. 测试程序 ====================

int main() {
    vector<vector<int>> M = {
        {0, 0, 5, 0, 0},
        {0, 0, 0, 0, 8},
        {0, 3, 0, 0, 0},
        {0, 0, 9, 0, 0}
    };

    SparseMatrix A = compress(M);

    cout << "原矩阵三元组表：" << endl;
    printTriples(A);

    cout << "\n普通转置：" << endl;
    printMatrix(transpose(A));

    cout << "\n快速转置：" << endl;
    printMatrix(fastTranspose(A));

    cout << "\n矩阵相加 A+A：" << endl;
    printMatrix(add(A, A));

    return 0;
}

/*
 * 时间复杂度：
 *
 * m：矩阵行数
 * n：矩阵列数
 * t：非零元素数量
 *
 * 矩阵压缩：O(m*n)
 * 普通转置：O(n*t)
 * 快速转置：O(n+t)
 * 矩阵加法：O(t1+t2)
 *
 * 易错点：
 *
 * 1. 转置时不仅交换元素行列号，
 *    还需要交换矩阵总行数和总列数。
 *
 * 2. 转置后仍要保证三元组表有序。
 *
 * 3. 快速转置必须提前resize。
 *
 * 4. 每次存入元素后，rowStart需要加1。
 *
 * 5. 矩阵加法的结果为0时不存储。
 */
