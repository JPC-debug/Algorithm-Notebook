
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

/*
 * 数据结构：广义表
 *
 * utype = 0：表头结点
 * utype = 1：原子结点
 * utype = 2：子表结点
 *
 * tlink：同层后继指针
 * hlink：子表头指针
 *
 * 本模板不支持共享表及递归表。
 */

// ==================== 1. 结点定义 ====================

struct GenListNode {
    int utype;

    union {
        int ref;
        char value;
        GenListNode* hlink;
    } info;

    GenListNode* tlink;
};

// 创建指定类型的结点
GenListNode* createNode(int type) {
    GenListNode* p = new GenListNode{};

    p->utype = type;
    p->tlink = nullptr;

    return p;
}

// ==================== 2. 建立广义表 ====================

// pos记录当前读取位置，递归时共享该变量
// 假设输入格式合法，且不包含空格
GenListNode* createList(const string& s, int& pos) {
    GenListNode* head = createNode(0);
    GenListNode* tail = head;

    pos++;  // 跳过当前表的左括号

    while (s[pos] != ')') {
        if (s[pos] == ',') {
            pos++;
            continue;
        }

        GenListNode* p;

        if (s[pos] == '(') {
            // 子表结点：递归建立子表
            p = createNode(2);
            p->info.hlink = createList(s, pos);

        } else {
            // 原子结点
            p = createNode(1);
            p->info.value = s[pos];
            pos++;
        }

        // 尾插法连接同一层结点
        tail->tlink = p;
        tail = p;
    }

    pos++;  // 跳过当前表的右括号

    return head;
}

// ==================== 3. 获取表头 ====================

GenListNode* getHead(GenListNode* ls) {
    return ls->tlink;
}

// ==================== 4. 获取长度 ====================

int length(GenListNode* ls) {
    int count = 0;

    for (GenListNode* p = ls->tlink;
         p != nullptr; p = p->tlink) {
        count++;
    }

    return count;
}

// ==================== 5. 获取深度 ====================

int depth(GenListNode* ls) {
    int maxDepth = 0;

    for (GenListNode* p = ls->tlink;
         p != nullptr; p = p->tlink) {

        // 只对子表进行递归
        if (p->utype == 2) {
            maxDepth = max(
                maxDepth, depth(p->info.hlink)
            );
        }
    }

    // 当前表自身也算一层，空表返回1
    return maxDepth + 1;
}

// ==================== 6. 递归复制 ====================

GenListNode* copy(GenListNode* p) {
    if (p == nullptr) {
        return nullptr;
    }

    GenListNode* q = createNode(p->utype);

    if (p->utype == 0) {
        q->info.ref = 0;

    } else if (p->utype == 1) {
        q->info.value = p->info.value;

    } else {
        // 复制子表
        q->info.hlink = copy(p->info.hlink);
    }

    // 复制后续结点
    q->tlink = copy(p->tlink);

    return q;
}

// ==================== 7. 获取表尾 ====================

// 返回独立的新表；空表没有表尾
GenListNode* getTail(GenListNode* ls) {
    if (ls->tlink == nullptr) {
        return nullptr;
    }

    GenListNode* tail = createNode(0);

    // 复制除第一个元素之外的所有结点
    tail->tlink = copy(ls->tlink->tlink);

    return tail;
}

// ==================== 8. 判断相等 ====================

bool equal(GenListNode* s, GenListNode* t) {
    if (s == nullptr || t == nullptr) {
        return s == t;
    }

    if (s->utype != t->utype) {
        return false;
    }

    if (s->utype == 1 &&
        s->info.value != t->info.value) {
        return false;
    }

    // 比较子表结构及内容
    if (s->utype == 2 &&
        !equal(s->info.hlink, t->info.hlink)) {
        return false;
    }

    // 比较同层后续元素
    return equal(s->tlink, t->tlink);
}

// ==================== 9. 删除指定原子 ====================

void deleteValue(GenListNode* ls, char x) {
    GenListNode* prev = ls;
    GenListNode* p = ls->tlink;

    while (p != nullptr) {
        if (p->utype == 1 && p->info.value == x) {
            prev->tlink = p->tlink;
            delete p;

            // 通过前驱找到下一结点
            p = prev->tlink;

        } else {
            if (p->utype == 2) {
                deleteValue(p->info.hlink, x);
            }

            prev = p;
            p = p->tlink;
        }
    }
}

// ==================== 10. 输出广义表 ====================

void print(GenListNode* ls) {
    cout << "(";

    GenListNode* p = ls->tlink;

    while (p != nullptr) {
        if (p->utype == 1) {
            cout << p->info.value;

        } else if (p->utype == 2) {
            print(p->info.hlink);
        }

        if (p->tlink != nullptr) {
            cout << ",";
        }

        p = p->tlink;
    }

    cout << ")";
}

// ==================== 11. 释放广义表 ====================

// 只适用于不存在共享和循环引用的广义表
void destroy(GenListNode* ls) {
    if (ls == nullptr) {
        return;
    }

    GenListNode* p = ls->tlink;

    while (p != nullptr) {
        GenListNode* next = p->tlink;

        // 先递归释放子表
        if (p->utype == 2) {
            destroy(p->info.hlink);
        }

        delete p;
        p = next;
    }

    // 最后释放表头结点
    delete ls;
}

// ==================== 12. 测试程序 ====================

int main() {
    string s = "(a,(b,c),(d,(e,f)))";
    int pos = 0;

    GenListNode* L = createList(s, pos);

    cout << "原广义表：";
    print(L);
    cout << endl;

    cout << "长度：" << length(L) << endl;
    cout << "深度：" << depth(L) << endl;

    cout << "表头：" << getHead(L)->info.value
         << endl;

    GenListNode* T = getTail(L);

    cout << "表尾：";
    print(T);
    cout << endl;

    GenListNode* C = copy(L);

    cout << "复制后是否相等："
         << boolalpha << equal(L, C) << endl;

    deleteValue(L, 'b');

    cout << "删除b之后：";
    print(L);
    cout << endl;

    cout << "删除后是否相等："
         << equal(L, C) << endl;

    // 释放三张独立的广义表
    destroy(L);
    destroy(T);
    destroy(C);

    return 0;
}

/*
 * 复杂度分析：
 *
 * 设N为所有层的结点总数，n为顶层元素数量，
 * d为广义表的深度。
 *
 * 获取表头：O(1)
 * 获取长度：O(n)
 * 获取深度：O(N)
 * 建立广义表：O(N)
 * 复制广义表：O(N)
 * 删除指定原子：O(N)
 * 释放广义表：O(N)
 * 比较广义表：最坏O(N)，N取总比较规模
 *
 * 深度、删除、释放的递归栈空间：O(d)
 * 复制与比较由于同层也采用递归，
 * 最坏递归栈空间为O(N)。
 *
 * 易错点：
 *
 * 1. 表尾一定是广义表。
 * 2. 空表的深度为1，原子的深度为0。
 * 3. 长度只统计最外层元素。
 * 4. tlink负责同层移动。
 * 5. hlink负责进入子表。
 * 6. 删除结点后不能继续访问该结点。
 * 7. 共享表不能直接套用本模板的释放算法。
 */
