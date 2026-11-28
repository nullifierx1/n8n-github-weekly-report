#include <iostream>

struct Node {
    double value;
    Node* prev;
    Node* next;
};

void printList(const Node* head) {
    if (!head) std::cout << "(empty)";

    const Node* current = head;
    while (current != nullptr) {
        std::cout << current->value << ' ';
        current = current->next;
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
    char again = 'Y';
    while (again == 'Y' || again == 'y') {
        int count;

        std::cout << "Number of elements: ";
        std::cin >> count;
        if (std::cin.fail() || count < 0) return 1;

        Node* head = nullptr;
        Node* tail = nullptr;
        if (count > 0) 
			std::cout << "Enter the elements: ";

        for (int i = 0; i < count; ++i) {
            double value;
            std::cin >> value;
            if (std::cin.fail()) {
                deleteList(head);
                return 1;
            }

            Node* node = new Node{value, tail, nullptr};

            if (tail) tail->next = node;
            else head = node;
            tail = node;
        }

        std::cout << "Original list: ";
        printList(head);

        Node* current = head;
        while (current != nullptr && current->next != nullptr) {
            Node* removed = current->next;
            current->next = removed->next;

            if (current->next != nullptr) {
                current->next->prev = current;
            }

            delete removed;
            current = current->next;
        }

        std::cout << "Result: ";
        printList(head);
        deleteList(head);

        std::cout << "Start again (Y/N)? ";
        std::cin >> again;
        if (std::cin.fail()) break;
    }
}