 // BST.h - Binary Search Tree implemented using class templates
#ifndef BST_H
#define BST_H //header file

#include <iostream>
using namespace std;

template <typename T>
class BST {
private:
    struct Node {
        T data;
        Node *left, *right;
        Node(const T &val) : data(val), left(nullptr), right(nullptr) {}
    };

    Node *root;

    Node *insert(Node *node, const T &val, bool &inserted) {
        if (node == nullptr) {
            inserted = true;
            return new Node(val);
        }
        if (val < node->data)
            node->left = insert(node->left, val, inserted);
        else if (val > node->data)
            node->right = insert(node->right, val, inserted);
        // equal values are ignored (no duplicates)
        return node;
    }

    Node *findMin(Node *node) const {
        while (node && node->left)
            node = node->left;
        return node;
    }

    Node *findMax(Node *node) const {
        while (node && node->right)
            node = node->right;
        return node;
    }

    Node *remove(Node *node, const T &val, bool &removed) {
        if (node == nullptr)
            return nullptr;
        if (val < node->data)
            node->left = remove(node->left, val, removed);
        else if (val > node->data)
            node->right = remove(node->right, val, removed);
        else {
            removed = true;
            if (node->left == nullptr) {
                Node *temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == nullptr) {
                Node *temp = node->left;
                delete node;
                return temp;
            }
            // two children: replace with inorder successor
            Node *succ = findMin(node->right);
            node->data = succ->data;
            bool dummy = false;
            node->right = remove(node->right, succ->data, dummy);
        }
        return node;
    }

    bool search(Node *node, const T &val) const {
        if (node == nullptr)
            return false;
        if (val == node->data)
            return true;
        return (val < node->data) ? search(node->left, val)
                                  : search(node->right, val);
    }

    void inorder(Node *node) const {
        if (!node) return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(Node *node) const {
        if (!node) return;
        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node *node) const {
        if (!node) return;
        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    int height(Node *node) const {
        if (!node) return 0;
        int l = height(node->left);
        int r = height(node->right);
        return 1 + (l > r ? l : r);
    }

    int count(Node *node) const {
        if (!node) return 0;
        return 1 + count(node->left) + count(node->right);
    }

    void destroy(Node *node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    // copying disabled to avoid shallow-copy double-free
    BST(const BST &) = delete;
    BST &operator=(const BST &) = delete;

    bool insert(const T &val) {
        bool inserted = false;
        root = insert(root, val, inserted);
        return inserted;
    }

    bool remove(const T &val) {
        bool removed = false;
        root = remove(root, val, removed);
        return removed;
    }

    bool search(const T &val) const { return search(root, val); }

    bool isEmpty() const { return root == nullptr; }

    bool getMin(T &out) const {
        Node *n = findMin(root);
        if (!n) return false;
        out = n->data;
        return true;
    }

    bool getMax(T &out) const {
        Node *n = findMax(root);
        if (!n) return false;
        out = n->data;
        return true;
    }

    int height() const { return height(root); }
    int size() const { return count(root); }

    void inorder() const { inorder(root); cout << endl; }
    void preorder() const { preorder(root); cout << endl; }
    void postorder() const { postorder(root); cout << endl; }
};

#endif // BST_H
