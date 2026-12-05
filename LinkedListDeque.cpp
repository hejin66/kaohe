#include <iostream>
#include <cassert>

// 双向链表实现的双端队列（Deque）
// 技巧：用一个"哨兵节点"（永远存在、不存真实数据的哑节点）简化边界处理
// 空队列时：哨兵的 next 和 prev 都指向自己
class LinkedListDeque {
public:
    LinkedListDeque() {
        // TODO 1: 创建哨兵节点，让它的 next 和 prev 都指向自己
        //         初始化 count = 0
        sentinel = new Node(0, nullptr, nullptr);
        sentinel->next = sentinel;
        sentinel->prev = sentinel;
        count = 0;
    }

    void addFirst(int item) {
        // TODO 2: 在哨兵后面插入新节点（头部）
        // 思路：new 一个节点，插到 sentinel 和 sentinel->next 之间（注意要接好 4 条指针）
        Node* newNode = new Node(item, sentinel, sentinel->next);
        sentinel->next->prev = newNode;
        sentinel->next = newNode;
        count++;
    }

    void addLast(int item) {
        // TODO 3: 在哨兵前面插入新节点（尾部）
        // 思路：插到 sentinel->prev 和 sentinel 之间
        Node* newNode = new Node(item, sentinel->prev, sentinel);
        sentinel->prev->next = newNode;
        sentinel->prev = newNode;
        count++;
    }

    bool isEmpty() {
        // TODO 4: count == 0（或者 sentinel->next == sentinel）
        return count == 0;
    }

    int size() {
        // TODO 5: 返回 count
        return count;
    }

    int removeFirst() {
        // TODO 6: 删除哨兵后面的节点（头部），返回它的值
        // 注意：空队列时返回 -1 或 assert，别崩
        if (isEmpty()) return -1;
        Node* first = sentinel->next;
        int val = first->item;
        sentinel->next = first->next;
        first->next->prev = sentinel;
        delete first;
        count--;
        return val;
    }

    int removeLast() {
        // TODO 7: 删除哨兵前面的节点（尾部），返回它的值
        if (isEmpty()) return -1;
        Node* last = sentinel->prev;
        int val = last->item;
        sentinel->prev = last->prev;
        last->prev->next = sentinel;
        delete last;
        count--;
        return val;
    }

    int get(int index) {
        // TODO 8: 迭代版——从 sentinel->next 开始，往前走 index 步，返回那个节点的值
        // 注意：index 越界返回 -1
        if (index < 0 || index >= count) return -1;
        Node* cur = sentinel->next;
        for (int i = 0; i < index; i++) {
            cur = cur->next;
        }
        return cur->item;
    }

    int getRecursive(int index) {
        // TODO 9: 递归版——调用下面的私有辅助函数，从第一个真实节点开始
        return getRecursiveHelper(sentinel->next, index);
    }

private:
    struct Node {
        int item;
        Node* prev;
        Node* next;
        Node(int i, Node* p, Node* n) : item(i), prev(p), next(n) {}
    };

    // 递归辅助函数：从 node 出发，找第 index 个
    int getRecursiveHelper(Node* node, int index) {
        // TODO 10: index == 0 → 返回 node->item
        //          否则递归 node->next, index-1
        //          注意 node 为空（越界）返回 -1
        if (node == nullptr || node == sentinel) return -1;
        if (index == 0) return node->item;
        return getRecursiveHelper(node->next, index - 1);
    }

    Node* sentinel;  // 哨兵节点
    int count;       // 元素个数
};

int main() {
    LinkedListDeque d;
    assert(d.isEmpty() == true);
    assert(d.size() == 0);

    d.addFirst(1);
    d.addLast(2);
    d.addFirst(0);
    // 现在顺序应该是 0 1 2

    assert(d.size() == 3);
    assert(d.isEmpty() == false);
    assert(d.get(0) == 0);
    assert(d.get(1) == 1);
    assert(d.get(2) == 2);
    assert(d.getRecursive(0) == 0);
    assert(d.getRecursive(2) == 2);
    assert(d.get(99) == -1);       // 越界返回 -1

    assert(d.removeFirst() == 0);  // 去掉 0，剩 1 2
    assert(d.removeLast() == 2);   // 去掉 2，剩 1
    assert(d.size() == 1);
    assert(d.removeFirst() == 1);
    assert(d.isEmpty() == true);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
