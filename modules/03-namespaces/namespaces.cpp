#include <iostream>
#include <string>

// Custom namespace grouping app-related data and functions
namespace MyApp {
    // Variable inside the MyApp namespace
    std::string appName = "Course Tracker";
    int version = 1;

    // Function inside the MyApp namespace
    void display() {
        std::cout << "Displaying from MyApp namespace\n";
    }

    // Another function using variables from the same namespace
    void showInfo() {
        std::cout << "App: " << appName << " (v" << version << ")\n";
    }

    // Function with parameters inside the namespace
    void greetUser(const std::string& userName) {
        std::cout << "Welcome to " << appName << ", " << userName << "!\n";
    }

    // Nested namespace (namespace inside another namespace)
    namespace Settings {
        bool darkMode = true;

        void printTheme() {
            std::cout << "Dark mode: " << std::boolalpha << darkMode << '\n';
        }
    }
}

// Second namespace with a function that has the SAME name (display)
// This does not conflict with MyApp::display()
namespace Logger {
    void display() {
        std::cout << "[LOG] Displaying from Logger namespace\n";
    }
}

int main() {
    // Accessing functions and variables using the scope resolution operator (::)
    MyApp::display();
    MyApp::showInfo();
    MyApp::greetUser("Cristian");

    // Modifying a variable inside a namespace
    MyApp::version = 2;
    MyApp::showInfo();

    // Accessing a nested namespace
    MyApp::Settings::printTheme();

    // Calling the same function name from a different namespace (no conflict)
    Logger::display();

    // You can also bring a single symbol into scope with 'using'
    using Logger::display;
    display(); // Calls Logger::display() directly

    return 0;
}
