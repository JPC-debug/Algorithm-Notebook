# Algorithm-Notebook

个人 C++ 算法与数据结构学习笔记。

本仓库用于长期记录学习过程中具有代表性的算法、通用代码模板、核心思想以及常见易错点，不断积累和完善自己的算法知识体系。

## 一、学习目标

- 掌握常见数据结构与算法
- 积累可复用的 C++ 代码模板
- 提升独立编程与问题解决能力
- 记录学习过程中的错误与经验
- 为课程考试、笔试和技术面试做好准备

## 二、仓库目录

| 序号 | 目录 | 学习内容 |
| --- | --- | --- |
| 01 | 01-Basic | 基础算法、排序、二分查找、前缀和 |
| 02 | 02-Array | 数组、顺序表、双指针、滑动窗口 |
| 03 | 03-LinkedList | 单链表、循环链表、双向循环链表 |
| 04 | 04-Stack-Queue | 顺序栈、链式栈、表达式求值、汉诺塔、循环队列、链式队列、优先级队列、双端队列 |
| 05 | 05-Tree | 二叉树、搜索树、树的遍历 |
| 06 | 06-Graph | 邻接矩阵、邻接表、DFS、BFS、最短路径 |
| 07 | 07-Backtracking | 回溯算法、迷宫搜索、排列、组合、子集 |
| 08 | 08-DynamicProgramming | 动态规划、背包问题 |
| 09 | 09-Greedy | 贪心算法 |
| [09-Sorting](09-Sorting/) | 排序算法 |

## 三、模板记录规范

每个算法模板尽可能包含以下内容：

1. 算法名称
2. 适用场景
3. 核心思想
4. C++ 标准代码模板
5. 关键代码注释
6. 时间复杂度
7. 空间复杂度
8. 常见错误
9. 相关经典题目

## 四、学习原则

- 先理解算法原理，再编写代码。
- 不盲目背诵代码，注重理解每一步操作。
- 从具体题目中提取具有通用性的算法模板。
- 对容易遗忘和出错的知识点进行重点记录。
- 定期复习已有模板，尝试独立默写。
- 持续维护仓库，不断完善已有内容。

## 五、更新日志

### 2026-12-07

- 创建 Algorithm-Notebook 仓库。
- 建立算法与数据结构分类目录。
- 制定代码模板记录规范。
- 正式开始长期维护算法学习笔记。

### 2026-12-10

完成线性表相关数据结构的学习，新增以下代码模板：

| 代码模板 | 主要内容 |
| --- | --- |
| [SeqList.cpp](02-Array/SeqList.cpp) | 顺序表的初始化、增删查改 |
| [SinglyLinkedList.cpp](03-LinkedList/SinglyLinkedList.cpp) | 单链表、头插法、尾插法、增删查改 |
| [CircularLinkedList.cpp](03-LinkedList/CircularLinkedList.cpp) | 循环链表的建立及基本操作 |
| [DoublyCircularLinkedList.cpp](03-LinkedList/DoublyCircularLinkedList.cpp) | 双向循环链表、双向遍历、两端增删 |

所有模板均包含核心代码、中文注释、时间复杂度分析、测试示例及常见易错点。

### 2026-12-12

完成第3章栈和队列的学习，新增以下代码模板：

| 代码模板 | 主要内容 |
| --- | --- |
| [SeqStack.cpp](04-Stack-Queue/SeqStack.cpp) | 顺序栈的基本操作 |
| [LinkedStack.cpp](04-Stack-Queue/LinkedStack.cpp) | 链式栈的基本操作 |
| [Expression.cpp](04-Stack-Queue/Expression.cpp) | 中缀转后缀、前缀求值、后缀求值、双栈求值 |
| [Hanoi.cpp](04-Stack-Queue/Hanoi.cpp) | 汉诺塔的递归与非递归实现 |
| [CircularQueue.cpp](04-Stack-Queue/CircularQueue.cpp) | 循环队列、判空判满、长度计算 |
| [LinkedQueue.cpp](04-Stack-Queue/LinkedQueue.cpp) | 链式队列的基本操作 |
| [PriorityQueue.cpp](04-Stack-Queue/PriorityQueue.cpp) | 基于有序数组的优先级队列 |
| [Deque.cpp](04-Stack-Queue/Deque.cpp) | 基于循环数组的双端队列 |
| [MazeDFS.cpp](07-Backtracking/MazeDFS.cpp) | 迷宫搜索、递归DFS与显式栈实现 |

本次重点学习：

- 栈与队列的顺序存储和链式存储。
- 表达式转换与求值。
- 递归调用栈及递归转非递归。
- DFS搜索与回溯算法。
- 循环队列的取模运算。
- C++ STL中的stack、queue、priority_queue和deque。

所有新增模板均包含必要的中文注释、复杂度分析、测试示例及常见易错点。


### 2026-12-13

完成第4章「数组、串与广义表」的学习，新增以下代码模板：

| 代码模板 | 主要内容 |
| --- | --- |
| [CompressedMatrix.cpp](02-Array/CompressedMatrix.cpp) | 对称矩阵、三对角矩阵的压缩存储 |
| [SparseMatrix.cpp](02-Array/SparseMatrix.cpp) | 三元组表、普通转置、快速转置、矩阵加法 |
| [StringMatching.cpp](02-Array/StringMatching.cpp) | BF算法、next数组计算、KMP算法 |
| [GeneralizedList.cpp](03-LinkedList/GeneralizedList.cpp) | 广义表的建立、遍历、复制、比较、删除及释放 |

本次重点学习：

- 多维数组的存储地址计算
- 特殊矩阵的压缩存储
- 稀疏矩阵的快速转置算法
- 字符串模式匹配与KMP算法
- 广义表的链式存储与递归算法


### 2026-12-14
### 第5章 树与二叉树
- 树与二叉树的基本概念及性质
- 二叉树的顺序存储与链式存储
- 二叉树的递归与非递归遍历
- 根据遍历序列重建二叉树
- 卡特兰数
- 线索二叉树
- 树与森林的存储、转换和遍历
- 大根堆与小根堆
- 哈夫曼树与哈夫曼编码


| 文件 | 主要内容 |
| --- | --- |
| [BuildTree.cpp](05-Tree/BuildTree.cpp) | 二叉树的建立 |
| [BinaryTreeStorage.cpp](05-Tree/BinaryTreeStorage.cpp) | 二叉树的存储结构 |
| [BinaryTree.cpp](05-Tree/BinaryTree.cpp) | 递归遍历及基本操作 |
| [BinaryTreeIterative.cpp](05-Tree/BinaryTreeIterative.cpp) | 非递归遍历及括号建树 |
| [ThreadedBinaryTree.cpp](05-Tree/ThreadedBinaryTree.cpp) | 线索二叉树及基本操作 |
| [GeneralTree.cpp](05-Tree/GeneralTree.cpp) | 普通树与森林 |
| [Heap.cpp](05-Tree/Heap.cpp) | 大根堆、小根堆及STL优先级队列 |

### 2026-12-23

完成第9章排序算法的学习，新增以下代码模板：

| 代码模板 | 主要内容 |
| --- | --- |
| [Sorting.cpp](09-Sorting/Sorting.cpp) | 冒泡、直接插入、折半插入、希尔、快速、非递归快速、直接选择、堆、归并、基数及桶排序 |

本次重点学习：

- 各类排序算法的基本原理及代码实现。
- 时间复杂度、空间复杂度和稳定性的比较。
- 快速排序的 Partition 划分函数。
- 最大堆的建立、向下调整及堆排序。
- 归并排序的递归与双指针归并。
- 基数排序的分配与收集。
- 基于队列的非递归快速排序。

所有排序模板均通过编译及2299项自测。



## 六、开发语言

- C++：主要学习与实现语言。

## 七、作者

- GitHub：[JPC-debug](https://github.com/JPC-debug)

## 八、许可证

本仓库采用 MIT License 开源许可证。

---

不求一日千里，但求日有所进。