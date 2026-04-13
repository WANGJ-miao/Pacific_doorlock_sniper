#include "doorlock_sniper/serial_sender.hpp"

#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>

//匿名命名空间， 只有当前cpp文件可见
namespace {
speed_t to_baudrate(int baudrate) {
  switch (baudrate) {
  case 9600:
    return B9600;
  case 19200:
    return B19200;
  case 38400:
    return B38400;
  case 57600:
    return B57600;
  case 115200:
    return B115200;
  case 230400:
    return B230400;
  case 460800:
    return B460800;
  case 921600:
    return B921600;
  default:
    return 0;
  }
}
} // namespace

SerialSender::SerialSender() = default;

SerialSender::~SerialSender() { close(); }

bool SerialSender::open_port(const std::string &device, int baudrate) {
  if (fd_ >= 0) {
    close();
  }

	//O:open, RD:read, WR:write, NOCTTY:no controlling terminal
  fd_ = ::open(device.c_str(), O_RDWR | O_NOCTTY | O_SYNC);
  if (fd_ < 0) {
    return false;
  }

  termios tty{};
  if (tcgetattr(fd_, &tty) != 0) {
    close();
    return false;
  }

  const speed_t speed = to_baudrate(baudrate);
  if (speed == 0) {
    close();
    return false;
  }

  if (cfsetospeed(&tty, speed) != 0 || cfsetispeed(&tty, speed) != 0) {
    close();
    return false;
  }

  // 8N1, no flow control
  tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8;
	//clocal: local connection, CREAD:enable receiver
  tty.c_cflag |= CLOCAL | CREAD;
	//PARENB: parity enable
  tty.c_cflag &= ~PARENB;
	//使用一位停止位
  tty.c_cflag &= ~CSTOPB;
	//关闭硬件流控
  tty.c_cflag &= ~CRTSCTS;

  tty.c_iflag = 0;
  tty.c_oflag = 0;
  tty.c_lflag = 0;

	//cc:control character
  tty.c_cc[VMIN] = 0;
  tty.c_cc[VTIME] = 0;

	//把tty设置好的信息立刻应用到这个串口上 TCSANOW:terminal control set attribute now
  if (tcsetattr(fd_, TCSANOW, &tty) != 0) {
    close(); return false;
  }

	//flush rubbish left in the serial port
  tcflush(fd_, TCIOFLUSH);
  return true;
}

bool SerialSender::write(const uint8_t *data, size_t len) {
  if (fd_ < 0 || data == nullptr) {
    return false;
  }

  size_t total_written = 0;
  while (total_written < len) {
		//返回的n是成功写入的字节数
    const ssize_t n = ::write(fd_, data + total_written, len - total_written);
    if (n < 0) {
      if (errno == EINTR) {
        continue;
      }
      return false;
    }
    if (n == 0) {
      return false;
    }
    total_written += static_cast<size_t>(n);
  }

  return true;
}

bool SerialSender::close() {
  if (fd_ < 0) {
    return true;
  }

  const int ret = ::close(fd_);//这里::表示去全局找对应的函数， 而不是类内的函数::close
  fd_ = -1;
  return ret == 0;
}
