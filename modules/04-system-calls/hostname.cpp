#include <array>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <unistd.h>

int main() {
    std::array<char, 256> hostname{};

    // POSIX system call (unistd.h)
    if (gethostname(hostname.data(), hostname.size()) == 0) {
        std::cout << "Linux Host: " << hostname.data() << '\n';
    } else {
        std::cerr << "Error getting hostname: " << std::strerror(errno) << '\n';
        return 1;
    }

    return 0;
}
