#include <iostream>
#include <stdexcept>

class Hexagon {
public:
    Hexagon(double side, double angle) : side(side), angle(angle) {
        if (side <= 0 || angle != 120) {
            throw std::invalid_argument("Use a positive side and an angle of 120 degrees.");
        }
    }

    void print() const {
        std::cout << "Hexagon: side = " << side << ", angle = " << angle << '\n';
    }

private:
    double side;
    double angle;
};

int main() {
    const int array[] = {10, 20, 30, 40, 50};
    char again = 'Y';

    while (again == 'Y' || again == 'y') {
        int index = -1;
        std::cout << "Array index (0-4): ";
        std::cin >> index;

        try {
            if (index < 0 || index >= 5) {
                throw std::out_of_range("Array index is out of range.");
            }
            std::cout << "Array element: " << array[index] << '\n';
        } catch (const std::exception& error) {
            std::cout << error.what() << '\n';
        }

        double side = 0;
        double angle = 0;
        std::cout << "Hexagon side and angle: ";
        std::cin >> side >> angle;

        try {
            Hexagon hexagon(side, angle);
            hexagon.print();
        } catch (const std::exception& error) {
            std::cout << error.what() << '\n';
        }

        std::cout << "Start again (Y/N)? ";
        again = 'N';
        std::cin >> again;
    }
}
