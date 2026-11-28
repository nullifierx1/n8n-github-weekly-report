#include <algorithm>
#include <cstdint>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

struct Node {
    int value;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
};

std::unique_ptr<Node> buildTree(const std::vector<int>& values, std::size_t start,
                               std::size_t count, bool sorted) {
    if (count == 0) {
        return nullptr;
    }
    const std::size_t leftCount = count / 2;
    const std::size_t rootIndex = sorted ? start + leftCount : start;
    const std::size_t leftStart = sorted ? start : start + 1;
    return std::make_unique<Node>(Node{
        values[rootIndex],
        buildTree(values, leftStart, leftCount, sorted),
        buildTree(values, start + leftCount + 1, count - leftCount - 1, sorted)
    });
}

void printTree(const Node* node, const std::string& indent = "",
               const std::string& branch = "") {
    if (!node) {
        return;
    }
    printTree(node->right.get(), indent + "    ", "/-- ");
    std::cout << indent << branch << node->value << '\n';
    printTree(node->left.get(), indent + "    ", "\\-- ");
}

std::uint64_t productMagnitude(const Node* node, std::uint64_t product, std::uint64_t limit) {
    if (!node) {
        return product;
    }
    const std::int64_t value = node->value;
    const auto factor = static_cast<std::uint64_t>(value < 0 ? -value : value);
    if (factor != 0 && product > limit / factor) {
        throw std::overflow_error("Result is outside the signed 64-bit range.");
    }
    product = productMagnitude(node->left.get(), product * factor, limit);
    return productMagnitude(node->right.get(), product, limit);
}

std::int64_t calculateProduct(const Node* root, const std::vector<int>& values) {
    if (std::find(values.begin(), values.end(), 0) != values.end()) {
        return 0;
    }
    const bool negative = std::count_if(values.begin(), values.end(),
                                        [](int value) { return value < 0; }) % 2 != 0;
    const auto maxPositive = static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());
    const auto magnitude = productMagnitude(root, 1, maxPositive + negative);
    if (magnitude > maxPositive) {
        return std::numeric_limits<std::int64_t>::min();
    }
    const auto result = static_cast<std::int64_t>(magnitude);
    return negative ? -result : result;
}

int main() {
    std::cout << "Lab 5, variant 16: Find the product of all elements and build a binary search tree.\n";
    int count = 0;
    std::cout << "Number of nodes: ";
    if (!(std::cin >> count) || count <= 0) {
        std::cerr << "Enter a positive node count.\n";
        return 1;
    }

    std::vector<int> values(count);
    std::cout << "Enter " << count << " integers: ";
    for (int& value : values) {
        if (!(std::cin >> value)) {
            std::cerr << "Invalid integer.\n";
            return 1;
        }
    }

    auto root = buildTree(values, 0, values.size(), false);
    std::cout << "Balanced tree:\n";
    printTree(root.get());
    try {
        const auto product = calculateProduct(root.get(), values);
        std::cout << "Product: " << product << '\n';
    } catch (const std::overflow_error& error) {
        std::cout << "Product: " << error.what() << '\n';
    }

    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    root = buildTree(values, 0, values.size(), true);
    std::cout << "Binary search tree:\n";
    printTree(root.get());
}
