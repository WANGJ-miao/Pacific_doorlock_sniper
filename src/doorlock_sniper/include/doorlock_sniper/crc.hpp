#pragma once
#include <cstddef>
#include <cstdint>

uint8_t get_crc8_check_sum(const uint8_t *message, std::size_t length,
                           uint8_t crc);

bool verify_crc8_check_sum(const uint8_t *message, std::size_t length);

void append_crc8_check_sum(uint8_t *message, std::size_t length);

uint16_t get_crc16_check_sum(const uint8_t *message, std::size_t length,
                             uint16_t crc);

bool verify_crc16_check_sum(const uint8_t *message, std::size_t length);

void append_crc16_check_sum(uint8_t *message, std::size_t length);
