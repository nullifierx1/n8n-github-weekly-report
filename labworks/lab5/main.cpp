#include <algorithm>
#include <climits>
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
    return new Node{values[middle], buildTree(values, first, middle),
                    buildTree(values, middle + 1, last)};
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

bool multiplyTree(const Node* node, unsigned long long& product, unsigned long long limit) {
    if (!node) {
        return true;
    }
    long long value = node->value;
    unsigned long long factor = value < 0 ? -value : value;
    if (product > limit / factor) {
        return false;
    }
    product *= factor;
    return multiplyTree(node->left, product, limit) && multiplyTree(node->right, product, limit);
}

int main() {
    std::cout << "Lab 5, variant 16: Find the product of all elements and build a search tree.\n";
    int count;
    std::cout << "Number of nodes: ";
    if (!(std::cin >> count) || count <= 0) {
        return 1;
    }

    std::vector<int> values(count);
    bool hasZero = false;
    bool negative = false;
    std::cout << "Enter the integers: ";
    for (int& value : values) {
        if (!(std::cin >> value)) {
            return 1;
        }
        hasZero = hasZero || value == 0;
        if (value < 0) {
            negative = !negative;
        }
    }

    Node* root = buildTree(values, 0, count);
    std::cout << "Balanced tree:\n";
    printTree(root);

    unsigned long long product = 1;
    unsigned long long limit = static_cast<unsigned long long>(LLONG_MAX) + negative;
    std::cout << "Product: ";
    if (hasZero) {
        std::cout << 0;
    } else if (multiplyTree(root, product, limit)) {
        if (negative) {
            std::cout << '-';
        }
        std::cout << product;
    } else {
        std::cout << "outside the signed 64-bit range";
    }
    std::cout << '\n';
    deleteTree(root);

    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    root = buildTree(values, 0, static_cast<int>(values.size()));
    std::cout << "Binary search tree:\n";
    printTree(root);
    deleteTree(root);
}
