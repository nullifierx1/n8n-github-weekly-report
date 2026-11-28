#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

class Hexagon {
public:
    Hexagon(double side, double angle) : side(side), angle(angle) {
        if (!std::isfinite(side) || side <= 0 || angle != 120) {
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
    std::cout << "Lab 4, variant 16: Handle invalid array indices and hexagon parameters.\n";
    const int array[] = {10, 20, 30, 40, 50};
    std::string line;
    do {
        std::cout << "Array index (0-4): ";
        if (!std::getline(std::cin, line)) {
            break;
        }

        try {
            std::istringstream input(line);
            int index;
            char extra;
            if (!(input >> index) || input >> extra) {
                throw std::invalid_argument("Enter an integer index.");
            }
            if (index < 0 || index >= 5) {
                throw std::out_of_range("Array index is out of range.");
            }
            std::cout << "Array element: " << array[index] << '\n';
        } catch (const std::exception& error) {
            std::cout << error.what() << '\n';
        }

        std::cout << "Hexagon side and angle: ";
        if (!std::getline(std::cin, line)) {
            break;
        }

        try {
            std::istringstream input(line);
            double side, angle;
            char extra;
            if (!(input >> side >> angle) || input >> extra) {
                throw std::invalid_argument("Enter two numbers.");
            }
            Hexagon hexagon(side, angle);
            hexagon.print();
        } catch (const std::exception& error) {
            std::cout << error.what() << '\n';
        }

        std::cout << "Start again (Y/N)? ";
    } while (std::getline(std::cin, line) && (line == "Y" || line == "y"));
}
