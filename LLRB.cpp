#include <iostream>
#include <cassert>

class LLRB {
public:
    LLRB() : root(nullptr) {}

    void put(int key, int value) {
        root = putHelper(root, key, value);
        root->isRed = false;
    }

    int get(int key) {
        Node* n = getHelper(root, key);
        return (n == nullptr) ? -1 : n->value;
    }

    bool containsKey(int key) {
        return getHelper(root, key) != nullptr;
    }

private:
    struct Node {
        int key;
        int value;
        Node *left, *right;
        bool isRed;
        Node(int k, int v) : key(k), value(v), left(nullptr), right(nullptr), isRed(true) {}
    };

    bool isRed(Node* n) {
        return (n != nullptr) && n->isRed;
    }

    Node* rotateLeft(Node* h) {
        Node* x = h->right;
        h->right = x->left;
        x->left = h;
        x->isRed = h->isRed;
        h->isRed = true;
        return x;
    }

    Node* rotateRight(Node* h) {
        Node* x = h->left;
        h->left = x->right;
        x->right = h;
        x->isRed = h->isRed;
        h->isRed = true;
        return x;
    }

    void flipColors(Node* h) {
        h->isRed = true;
        h->left->isRed = false;
        h->right->isRed = false;
    }

    Node* putHelper(Node* h, int key, int value) {
        if (h == nullptr) {
            return new Node(key, value);
        }
        if (key < h->key) {
            h->left = putHelper(h->left, key, value);
        } else if (key > h->key) {
            h->right = putHelper(h->right, key, value);
        } else {
            h->value = value;
        }

        if (isRed(h->right) && !isRed(h->left)) {
            h = rotateLeft(h);
        }
        if (isRed(h->left) && isRed(h->left->left)) {
            h = rotateRight(h);
        }
        if (isRed(h->left) && isRed(h->right)) {
            flipColors(h);
        }

        return h;
    }

    Node* getHelper(Node* node, int key) {
        if (node == nullptr) {
            return nullptr;
        }
        if (key < node->key) {
            return getHelper(node->left, key);
        } else if (key > node->key) {
            return getHelper(node->right, key);
        } else {
            return node;
        }
    }

    Node* root;
};

int main() {
    LLRB t;
    t.put(5, 50);
    t.put(3, 30);
    t.put(7, 70);
    t.put(1, 10);
    t.put(9, 90);
    t.put(6, 60);

    assert(t.get(5) == 50);
    assert(t.get(3) == 30);
    assert(t.get(7) == 70);
    assert(t.get(1) == 10);
    assert(t.get(9) == 90);
    assert(t.get(6) == 60);
    assert(t.get(100) == -1);

    assert(t.containsKey(5) == true);
    assert(t.containsKey(100) == false);

    t.put(5, 500);
    assert(t.get(5) == 500);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
