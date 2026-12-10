#include <array>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <string>
#include <termios.h>
#include <unistd.h>

int main() {
    // Open the hardware UART on the Raspberry Pi
    int fd = open("/dev/serial0", O_RDWR | O_NOCTTY);
    if (fd < 0) {
        std::cerr << "Error opening /dev/serial0: " << std::strerror(errno)
                  << '\n';
        return 1;
    }

    // Configure 115200 baud, raw mode, blocking until at least 1 byte arrives
    struct termios tty{};
    if (tcgetattr(fd, &tty) != 0) {
        std::cerr << "Error in tcgetattr: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }

    cfsetspeed(&tty, B115200);
    cfmakeraw(&tty);
    tty.c_cc[VMIN] = 1;   // Wait for at least 1 byte
    tty.c_cc[VTIME] = 1;  // 0.1s inter-byte timeout after first byte

    if (tcsetattr(fd, TCSANOW, &tty) != 0) {
        std::cerr << "Error in tcsetattr: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }

    tcflush(fd, TCIOFLUSH);
    std::cout << "Raspberry Pi waiting for message on /dev/serial0...\n";

    // Read message from the PC
    std::array<char, 256> buffer{};
    ssize_t received = read(fd, buffer.data(), buffer.size() - 1);
    if (received < 0) {
        std::cerr << "Error reading: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }

    std::cout << "RPi received: " << buffer.data();

    // Send a reply back to the PC
    std::string reply = "PONG from Raspberry Pi!\n";
    ssize_t sent = write(fd, reply.data(), reply.size());
    if (sent < 0) {
        std::cerr << "Error writing: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }
    std::cout << "RPi sent: " << reply;

    close(fd);
    return 0;
}
