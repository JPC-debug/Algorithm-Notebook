
#include <iostream>
using namespace std;

/*
 * 数据结构：单链表（Singly Linked List）
 *
 * 存储方式：链接存储，结点不一定连续。
 * 本模板采用带头结点的单链表。
 *
 * 头结点编号为0，首元结点编号为1。
 */

// ==================== 1. 结点定义 ====================

struct Node {
    int data;
    Node* next;

    // 构造函数：初始化新结点
    Node(int x) {
        data = x;
        next = nullptr;
    }
};

// ==================== 2. 头插法 ====================

// 在链表最前端插入元素：O(1)
void pushFront(Node* head, int x) {
    Node* newNode = new Node(x);

    // 先连接后面，再连接前面
    newNode->next = head->next;
    head->next = newNode;
}

// 使用头插法建立链表：O(n)
// 链表顺序与输入顺序相反
Node* buildFront(int n) {
    Node* head = new Node(0);

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        pushFront(head, x);
    }

    return head;
}

// ==================== 3. 尾插法 ====================

// 使用尾插法建立链表：O(n)
// 链表顺序与输入顺序相同
Node* buildRear(int n) {
    Node* head = new Node(0);
    Node* tail = head;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        Node* newNode = new Node(x);

        // 将新结点接入链表末尾
        tail->next = newNode;

        // 更新尾指针
        tail = newNode;
    }

    return head;
}

// ==================== 4. 判断链表是否为空 ====================

// 时间复杂度：O(1)
bool isEmpty(Node* head) {
    return head->next == nullptr;
}

// ==================== 5. 遍历链表 ====================

// 时间复杂度：O(n)
void print(Node* head) {
    // 跳过不存储有效数据的头结点
    Node* p = head->next;

    while (p != nullptr) {
        cout << p->data << " ";
        p = p->next;
    }

    cout << endl;
}

// ==================== 6. 求链表长度 ====================

// 时间复杂度：O(n)
int length(Node* head) {
    int count = 0;
    Node* p = head->next;

    while (p != nullptr) {
        count++;
        p = p->next;
    }

    return count;
}

// ==================== 7. 按值查找 ====================

// 查找值为x的结点，返回其地址
// 查找失败返回nullptr，最坏O(n)
Node* search(Node* head, int x) {
    Node* p = head->next;

    while (p != nullptr) {
        if (p->data == x) {
            return p;
        }

        p = p->next;
    }

    return nullptr;
}

// ==================== 8. 按位置查找 ====================

// 返回第i个结点的地址
// i=0表示头结点，i=1表示首元结点
// 最坏时间复杂度：O(n)
Node* locate(Node* head, int i) {
    if (i < 0) {
        return nullptr;
    }

    Node* p = head;
    int k = 0;

    while (p != nullptr && k < i) {
        p = p->next;
        k++;
    }

    return p;
}

// ==================== 9. 插入结点 ====================

// 在第i个位置插入元素x
// 最坏时间复杂度：O(n)
bool insert(Node* head, int i, int x) {
    if (i < 1) {
        return false;
    }

    // 找到插入位置的前驱结点
    Node* p = locate(head, i - 1);

    if (p == nullptr) {
        return false;
    }

    Node* newNode = new Node(x);

    // 先连接后继结点，避免丢失原链表
    newNode->next = p->next;

    // 再将新结点接入链表
    p->next = newNode;

    return true;
}

// ==================== 10. 删除结点 ====================

// 删除第i个有效结点
// 最坏时间复杂度：O(n)
bool remove(Node* head, int i) {
    if (i < 1) {
        return false;
    }

    // 找到待删除结点的前驱
    Node* p = locate(head, i - 1);

    // 判断前驱和待删除结点是否存在
    if (p == nullptr || p->next == nullptr) {
        return false;
    }

    // 保存待删除结点的地址
    Node* q = p->next;

    // 绕过待删除结点
    p->next = q->next;

    // 释放结点占用的内存
    delete q;

    return true;
}

// ==================== 11. 修改结点 ====================

// 修改第i个有效结点的数据
// 最坏时间复杂度：O(n)
bool setData(Node* head, int i, int x) {
    if (i < 1) {
        return false;
    }

    Node* p = locate(head, i);

    if (p == nullptr) {
        return false;
    }

    p->data = x;

    return true;
}

// ==================== 12. 释放链表 ====================

// 释放所有结点，包括头结点：O(n)
// 使用指针的引用，使原头指针最终变为nullptr
void destroy(Node*& head) {
    while (head != nullptr) {
        Node* q = head;

        // 必须先移动指针，再释放结点
        head = head->next;

        delete q;
    }
}

// ==================== 13. 测试程序 ====================

int main() {
    int n;
    cin >> n;

    // 使用尾插法建立链表
    Node* head = buildRear(n);

    cout << "初始链表：";
    print(head);

    // 测试头部插入
    pushFront(head, 5);

    cout << "头插后：";
    print(head);

    // 测试指定位置插入
    insert(head, 3, 99);

    cout << "插入后：";
    print(head);

    // 测试删除
    remove(head, 3);

    cout << "删除后：";
    print(head);

    // 测试按值查找
    Node* p = search(head, 30);

    if (p != nullptr) {
        cout << "查找成功：" << p->data << endl;
    }

    // 测试按位置查找
    p = locate(head, 2);

    if (p != nullptr) {
        cout << "第2个元素：" << p->data << endl;
    }

    // 测试修改
    setData(head, 2, 88);

    cout << "修改后：";
    print(head);

    cout << "链表长度：" << length(head) << endl;

    // 释放整个链表
    destroy(head);

    return 0;
}

/*
 * 测试输入：
 *
 * 5
 * 10 20 30 40 50
 *
 * 预期测试输出：
 *
 * 初始链表：10 20 30 40 50
 * 头插后：5 10 20 30 40 50
 * 插入后：5 10 99 20 30 40 50
 * 删除后：5 10 20 30 40 50
 * 查找成功：30
 * 第2个元素：10
 * 修改后：5 88 20 30 40 50
 * 链表长度：6
 *
 *
 * 时间复杂度（最坏情况）：
 *
 * 头部插入：          O(1)
 * 头部删除：          O(1)
 * 尾部插入（有尾指针）：O(1)
 * 已知前驱进行增删：   O(1)
 * 指定位置插入：       O(n)
 * 指定位置删除：       O(n)
 * 按值查找：          O(n)
 * 按位置查找：        O(n)
 * 修改指定位置：      O(n)
 * 遍历链表：          O(n)
 * 求链表长度：        O(n)
 * 建立链表：          O(n)
 * 释放链表：          O(n)
 *
 * 链表自身的存储空间为O(n)。
 * 上述操作的辅助空间复杂度为O(1)，
 * 不计新建结点本身占用的存储空间。
 *
 *
 * 四组核心代码：
 *
 * 1. 头插法
 * newNode->next = head->next;
 * head->next = newNode;
 *
 * 2. 尾插法
 * tail->next = newNode;
 * tail = newNode;
 *
 * 3. 中间插入
 * newNode->next = p->next;
 * p->next = newNode;
 *
 * 4. 删除结点
 * Node* q = p->next;
 * p->next = q->next;
 * delete q;
 *
 *
 * 常见易错点：
 *
 * 1. 头指针、头结点、首元结点不是同一概念。
 * 2. 新结点的next必须正确初始化。
 * 3. 头插法会使输入顺序反转。
 * 4. 尾插法需要及时更新tail。
 * 5. 遍历链表时应使用p=p->next，而不是p++。
 * 6. 插入时先连接后面，再连接前面。
 * 7. 删除时先修改指针，再释放内存。
 * 8. 不要访问已经被delete的结点。
 * 9. 插入和删除前需要判断指针是否为空。
 * 10. 按位置增删时，需要先找到前驱结点。
 * 11. 带头结点的链表遍历时应跳过头结点。
 * 12. 使用new申请的结点需要通过delete释放。
 * 13. 需要修改调用者的头指针时，使用Node*&。
 * 14. 本模板除destroy外的操作均要求头结点有效。
 */
