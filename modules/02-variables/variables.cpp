#include <iostream>
#include <string>

int main() {
    // Declarations with initialization
    int studentCount = 30;
    double temperature = 98.6;
    std::string courseName = "C++ Programming Fundamentals";
    bool isActive = true;

    // Declaration without initial value (will be filled by user input)
    std::string userName;
    int userAge = 0;

    std::cout << "Course: " << courseName << '\n';
    std::cout << "Students: " << studentCount << '\n';
    std::cout << "Temperature: " << temperature << '\n';
    std::cout << "Active: " << std::boolalpha << isActive << "\n\n";

    std::cout << "Enter your first name: ";
    std::cin >> userName;

    std::cout << "Enter your age: ";
    std::cin >> userAge;

    std::cout << "Hello, " << userName << "! You are " << userAge
              << " years old.\n";

    return 0;
}
