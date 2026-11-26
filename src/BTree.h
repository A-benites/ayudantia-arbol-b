#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <queue>
#include <utility>
#include <vector>

class BTree {
public:
    static BTree demo_tree() {
        BTree tree;
        tree.root_ = std::make_unique<Node>(std::vector<int>{10, 20});
        tree.root_->children.push_back(std::make_unique<Node>(std::vector<int>{5, 6}));
        tree.root_->children.push_back(std::make_unique<Node>(std::vector<int>{12, 15}));
        tree.root_->children.push_back(std::make_unique<Node>(std::vector<int>{25, 30}));
        return tree;
    }

    bool contains_recursive(int key) const {
        return contains_recursive(root_.get(), key);
    }

    bool contains_iterative(int key) const {
        // TODO 1: Recorre los nodos desde la raíz y elige el hijo con child_index.
        (void)key;
        return false;
    }

    std::vector<int> inorder_recursive() const {
        std::vector<int> result;
        inorder_recursive(root_.get(), result);
        return result;
    }

    std::vector<int> level_order_iterative() const {
        // TODO 2: Recorre los nodos por niveles usando std::queue.
        return {};
    }

    void insert(int key) {
        // TODO 3: Inserta una clave y divide la raíz cuando supere 3 claves.
        (void)key;
    }

    std::vector<int> root_keys() const {
        return root_ ? root_->keys : std::vector<int>{};
    }

    std::size_t height() const {
        return height(root_.get());
    }

private:
    struct Node {
        explicit Node(std::vector<int> values) : keys(std::move(values)) {}

        bool is_leaf() const {
            return children.empty();
        }

        std::vector<int> keys;
        std::vector<std::unique_ptr<Node>> children;
    };

    std::unique_ptr<Node> root_;

    static std::size_t child_index(const Node& node, int key) {
        return static_cast<std::size_t>(
            std::lower_bound(node.keys.begin(), node.keys.end(), key) - node.keys.begin());
    }

    static bool contains_recursive(const Node* node, int key) {
        if (node == nullptr) {
            return false;
        }

        const std::size_t index = child_index(*node, key);
        if (index < node->keys.size() && node->keys[index] == key) {
            return true;
        }
        if (node->is_leaf()) {
            return false;
        }
        return contains_recursive(node->children[index].get(), key);
    }

    static void inorder_recursive(const Node* node, std::vector<int>& result) {
        if (node == nullptr) {
            return;
        }

        for (std::size_t i = 0; i < node->keys.size(); ++i) {
            if (i < node->children.size()) {
                inorder_recursive(node->children[i].get(), result);
            }
            result.push_back(node->keys[i]);
        }
        if (node->children.size() > node->keys.size()) {
            inorder_recursive(node->children.back().get(), result);
        }
    }

    static std::size_t height(const Node* node) {
        if (node == nullptr) {
            return 0;
        }
        if (node->is_leaf()) {
            return 1;
        }
        return 1 + height(node->children.front().get());
    }
};
