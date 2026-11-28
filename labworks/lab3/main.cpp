#include <iostream>

struct Node {
    double value;
    Node* prev;
    Node* next;
};

void printList(const Node* head) {
    if (!head) {
        std::cout << "(empty)";
    }
    for (const Node* node = head; node; node = node->next) {
        std::cout << node->value << (node->next ? " " : "");
    }
    std::cout << '\n';
}

void deleteList(Node* head) {
    while (head) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

int main() {
    std::cout << "Lab 3, variant 16: Delete even positions from a doubly linked list of doubles.\n";
    char again;
    do {
        int count;
        std::cout << "Number of elements: ";
        if (!(std::cin >> count) || count < 0) {
            return 1;
        }

        Node* head = nullptr;
        Node* tail = nullptr;
        if (count > 0) {
            std::cout << "Enter the elements: ";
        }
        for (int i = 0; i < count; ++i) {
            double value;
            if (!(std::cin >> value)) {
                deleteList(head);
                return 1;
            }
            Node* node = new Node{value, tail, nullptr};
            if (tail) {
                tail->next = node;
            } else {
                head = node;
            }
            tail = node;
        }

        std::cout << "Original list: ";
        printList(head);

        for (Node* node = head; node && node->next; node = node->next) {
            Node* removed = node->next;
            node->next = removed->next;
            if (node->next) {
                node->next->prev = node;
            }
            delete removed;
        }

        std::cout << "Result: ";
        printList(head);
        deleteList(head);
        std::cout << "Start again (Y/N)? ";
    } while (std::cin >> again && (again == 'Y' || again == 'y'));
}
