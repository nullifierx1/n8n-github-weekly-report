#include <iostream>

struct Node {
    double value;
    Node* prev;
    Node* next;
};

class List {
public:
    List() = default;
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    ~List() {
        while (head_) {
            Node* next = head_->next;
            delete head_;
            head_ = next;
        }
    }

    void append(double value) {
        Node* node = new Node{value, tail_, nullptr};
        if (tail_) {
            tail_->next = node;
        } else {
            head_ = node;
        }
        tail_ = node;
    }

    void removeEvenPositions() {
        for (Node* odd = head_; odd && odd->next; odd = odd->next) {
            Node* even = odd->next;
            odd->next = even->next;
            if (odd->next) {
                odd->next->prev = odd;
            } else {
                tail_ = odd;
            }
            delete even;
        }
    }

    void print() const {
        if (!head_) {
            std::cout << "(empty)";
        }
        for (const Node* node = head_; node; node = node->next) {
            std::cout << node->value << (node->next ? " " : "");
        }
        std::cout << '\n';
    }

private:
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
};

int main() {
    std::cout << "Lab 3, variant 16: Remove even positions from a doubly linked list of doubles.\n";
    char again = 'N';
    do {
        {
            List list;
            int count = 0;
            std::cout << "Number of elements: ";
            if (!(std::cin >> count) || count < 0) {
                std::cerr << "Invalid number of elements.\n";
                return 1;
            }
            if (count > 0) {
                std::cout << "Enter " << count << " numbers: ";
            }
            for (int i = 0; i < count; ++i) {
                double value = 0;
                if (!(std::cin >> value)) {
                    std::cerr << "Invalid number.\n";
                    return 1;
                }
                list.append(value);
            }
            std::cout << "Original list: ";
            list.print();
            list.removeEvenPositions();
            std::cout << "Result: ";
            list.print();
        }
        std::cout << "Start again (Y/N)? ";
    } while (std::cin >> again && (again == 'Y' || again == 'y'));
}
