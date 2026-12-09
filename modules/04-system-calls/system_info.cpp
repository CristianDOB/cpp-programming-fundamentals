#include <array>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <sys/utsname.h>
#include <unistd.h>

int main() {
    // 1. Get the current Process ID (PID) using POSIX getpid()
    std::cout << "Process ID (PID): " << getpid() << '\n';

    // 2. Get the current working directory using POSIX getcwd()
    std::array<char, 1024> cwd{};
    if (getcwd(cwd.data(), cwd.size()) != nullptr) {
        std::cout << "Current directory: " << cwd.data() << '\n';
    } else {
        std::cerr << "Error getting current directory: "
                  << std::strerror(errno) << '\n';
        return 1;
    }

    // 3. Get OS and kernel information using POSIX uname()
    struct utsname sysInfo{};
    if (uname(&sysInfo) == 0) {
        std::cout << "OS: " << sysInfo.sysname << '\n';
        std::cout << "Kernel: " << sysInfo.release << '\n';
        std::cout << "Architecture: " << sysInfo.machine << '\n';
    } else {
        std::cerr << "Error getting system info: " << std::strerror(errno)
                  << '\n';
        return 1;
    }

    return 0;
}
