#include <iostream>

namespace MyApp {
    void display() {
        std::cout << "Displaying from MyApp namespace\n";
    }
}

namespace Logger {
    void display() {
        std::cout << "Displaying from Logger namespace\n";
    }
}

int main() {
    MyApp::display();
    Logger::display();

    return 0;
}
