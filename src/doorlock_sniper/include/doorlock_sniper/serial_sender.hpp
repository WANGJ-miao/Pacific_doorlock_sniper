#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
class SerialSender {
public:
  SerialSender();
  ~SerialSender();
  bool open_port(const std::string &device, int baudrate);
  bool write(const uint8_t *data, size_t len);
  bool close();

private:
  int fd_ = -1;
};
