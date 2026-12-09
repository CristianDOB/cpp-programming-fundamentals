#include <array>
#include <cerrno>
#include <cstring>
#include <fcntl.h>    // open(), O_RDWR, O_NOCTTY
#include <iostream>
#include <string>
#include <termios.h>  // termios, tcgetattr, tcsetattr, cfmakeraw, cfsetspeed
#include <unistd.h>   // write(), read(), usleep(), close()

int main() {
    // 1. Open the UART device
    // open() returns a File Descriptor (fd): an integer ID assigned by Linux
    // (0 = stdin, 1 = stdout, 2 = stderr, so the first opened file is
    // usually 3; -1 means error).
    // O_RDWR: read and write | O_NOCTTY: do not make this the controlling TTY.
    int fd = open("/dev/serial0", O_RDWR | O_NOCTTY);
    if (fd < 0) {
        std::cerr << "Error opening /dev/serial0: " << std::strerror(errno)
                  << '\n';
        return 1;
    }

    // 2. Configure UART: 115200 baud, raw mode (no echo, no special processing)
    struct termios tty{};
    if (tcgetattr(fd, &tty) != 0) {
        std::cerr << "Error in tcgetattr: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }

    cfsetspeed(&tty, B115200);
    cfmakeraw(&tty);
    tty.c_cc[VMIN] = 0;   // Non-blocking minimum bytes
    tty.c_cc[VTIME] = 10; // 1.0 second read timeout

    if (tcsetattr(fd, TCSANOW, &tty) != 0) {
        std::cerr << "Error in tcsetattr: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }

    tcflush(fd, TCIOFLUSH);

    // 3. Send a message through TX (Pin 8)
    std::string message = "Hello from C++ UART!\n";
    ssize_t bytesWritten = write(fd, message.data(), message.size());
    if (bytesWritten < 0) {
        std::cerr << "Error writing to UART: " << std::strerror(errno) << '\n';
        close(fd);
        return 1;
    }
    std::cout << "Sent (" << bytesWritten << " bytes): " << message;

    // Give the loopback a moment to receive the bytes
    usleep(5000000);

    // 4. Read the message back from RX (Pin 10)
    std::array<char, 256> buffer{};
    ssize_t bytesRead = read(fd, buffer.data(), buffer.size() - 1);
    if (bytesRead < 0) {
        std::cerr << "Error reading from UART: " << std::strerror(errno)
                  << '\n';
        close(fd);
        return 1;
    }

    std::cout << "Received (" << bytesRead << " bytes): " << buffer.data();

    // 5. Close the UART device
    close(fd);
    return 0;
}
