#include <array>
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

class RegularHexagon {
public:
    RegularHexagon(double side, double angle) : side_(side), angle_(angle) {
        if (!std::isfinite(side_) || side_ <= 0) {
            throw std::invalid_argument("The side must be a positive finite number.");
        }
        if (angle_ != 120) {
            throw std::invalid_argument("The interior angle must be 120 degrees.");
        }
    }

    void print() const {
        std::cout << "Regular hexagon: side = " << side_ << ", angle = " << angle_ << " degrees\n";
    }

private:
    double side_;
    double angle_;
};

int main() {
    std::cout << "Lab 4, variant 16: Handle an array index error and an invalid regular hexagon.\n";
    const std::array<int, 5> values{10, 20, 30, 40, 50};
    std::string line;
    do {
        std::cout << "Array index (0-4): ";
        if (!std::getline(std::cin, line)) {
            return 0;
        }
        try {
            std::istringstream input(line);
            int index = 0;
            if (!(input >> index) || !(input >> std::ws).eof()) {
                throw std::invalid_argument("Enter one integer index.");
            }
            if (index < 0 || index >= static_cast<int>(values.size())) {
                throw std::out_of_range("Array index is out of range.");
            }
            std::cout << "Array element: " << values[index] << '\n';
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }

        std::cout << "Hexagon side and interior angle in degrees: ";
        if (!std::getline(std::cin, line)) {
            return 0;
        }
        try {
            std::istringstream input(line);
            double side = 0;
            double angle = 0;
            if (!(input >> side >> angle) || !(input >> std::ws).eof()) {
                throw std::invalid_argument("Enter two numbers.");
            }
            RegularHexagon(side, angle).print();
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
        std::cout << "Start again (Y/N)? ";
    } while (std::getline(std::cin, line) && (line == "Y" || line == "y"));
}
