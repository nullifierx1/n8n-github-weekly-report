#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Node {
    int value;
    Node* left;
    Node* right;
};

Node* buildTree(const std::vector<int>& values, int first, int last) {
    if (first >= last) {
        return nullptr;
    }

    int middle = first + (last - first) / 2;
    Node* node = new Node;
    node->value = values[middle];
    node->left = buildTree(values, first, middle);
    node->right = buildTree(values, middle + 1, last);
    return node;
}

void printTree(const Node* node, int depth = 0) {
    if (!node) {
        return;
    }
    printTree(node->right, depth + 1);
    std::cout << std::string(depth * 4, ' ') << node->value << '\n';
    printTree(node->left, depth + 1);
}

void deleteTree(Node* node) {
    if (node) {
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
}

int treeProduct(const Node* node) {
    if (node == nullptr) {
        return 1;
    }

    int leftProduct = treeProduct(node->left);
    int rightProduct = treeProduct(node->right);
    return node->value * leftProduct * rightProduct;
}

int main() {
    std::cout << "Lab 5, variant 16: Find the product of all elements and build a search tree.\n";
    int count;
    std::cout << "Number of nodes: ";
    if (!(std::cin >> count) || count <= 0) {
        return 1;
    }

    std::vector<int> values(count);
    std::cout << "Enter the integers: ";
    for (int& value : values) {
        if (!(std::cin >> value)) {
            return 1;
        }
    }

    Node* root = buildTree(values, 0, count);
    std::cout << "Balanced tree:\n";
    printTree(root);

    int product = treeProduct(root);
    std::cout << "Product: " << product << '\n';
    deleteTree(root);

    std::sort(values.begin(), values.end());
    int uniqueCount = 1;
    for (int i = 1; i < count; ++i) {
        if (values[i] != values[uniqueCount - 1]) {
            values[uniqueCount] = values[i];
            ++uniqueCount;
        }
    }

    root = buildTree(values, 0, uniqueCount);
    std::cout << "Binary search tree:\n";
    printTree(root);
    deleteTree(root);
}
