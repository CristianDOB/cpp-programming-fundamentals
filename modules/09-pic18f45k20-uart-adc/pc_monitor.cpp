#include <array>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <termios.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    const char* port = (argc > 1) ? argv[1] : "/dev/ttyUSB0";

    // Open the USB-to-TTL adapter connected to the PIC18F45K20
    int fd = open(port, O_RDWR | O_NOCTTY);
    if (fd < 0) {
        std::cerr << "Error opening " << port << ": " << std::strerror(errno)
                  << '\n';
        return 1;
    }

    // Configure 9600 baud (matches PIC UART), raw mode
    struct termios tty{};
    if (tcgetattr(fd, &tty) != 0) {
        std::cerr << "Error in tcgetattr: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }

    cfsetspeed(&tty, B9600);
    cfmakeraw(&tty);
    tty.c_cc[VMIN] = 1;
    tty.c_cc[VTIME] = 1;

    if (tcsetattr(fd, TCSANOW, &tty) != 0) {
        std::cerr << "Error in tcsetattr: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }

    tcflush(fd, TCIOFLUSH);
    std::cout << "Listening to PIC18F45K20 on " << port << " (9600 baud)...\n";
    std::cout << "Press Ctrl+C to exit.\n\n";

    std::array<char, 256> buffer{};
    while (true) {
        ssize_t bytesRead = read(fd, buffer.data(), buffer.size() - 1);
        if (bytesRead < 0) {
            std::cerr << "Error reading UART: " << std::strerror(errno) << '\n';
            break;
        }
        if (bytesRead > 0) {
            buffer[(size_t)bytesRead] = '\0';
            std::cout << buffer.data() << std::flush;
        }
    }

    close(fd);
    return 0;
}
