#include <array>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <string>
#include <termios.h>
#include <unistd.h>

int main() {
    // Open the USB-to-TTL adapter on the PC
    int fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY);
    if (fd < 0) {
        std::cerr << "Error opening /dev/ttyUSB0: " << std::strerror(errno)
                  << '\n';
        return 1;
    }

    // Configure 115200 baud, raw mode, 2.0s read timeout
    struct termios tty{};
    if (tcgetattr(fd, &tty) != 0) {
        std::cerr << "Error in tcgetattr: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }

    cfsetspeed(&tty, B115200);
    cfmakeraw(&tty);
    tty.c_cc[VMIN] = 0;
    tty.c_cc[VTIME] = 20;  // 2.0 seconds timeout

    if (tcsetattr(fd, TCSANOW, &tty) != 0) {
        std::cerr << "Error in tcsetattr: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }

    tcflush(fd, TCIOFLUSH);

    // Send a message to the Raspberry Pi
    std::string msg = "PING from Core i5!\n";
    ssize_t sent = write(fd, msg.data(), msg.size());
    if (sent < 0) {
        std::cerr << "Error writing: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }
    std::cout << "PC sent: " << msg;

    // Wait for the Raspberry Pi's reply
    std::array<char, 256> buffer{};
    ssize_t received = read(fd, buffer.data(), buffer.size() - 1);
    if (received < 0) {
        std::cerr << "Error reading: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }

    if (received == 0) {
        std::cout << "No reply (timeout).\n";
    } else {
        std::cout << "PC received: " << buffer.data();
    }

    close(fd);
    return 0;
}
