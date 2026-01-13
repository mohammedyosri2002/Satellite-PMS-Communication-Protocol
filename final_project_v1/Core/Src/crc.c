#include "crc.h"

uint8_t reflect8(uint8_t b) {
    uint8_t r = 0;
    for (uint8_t i = 0; i < 8; ++i)
        if (b & (1u << i)) r |= (1u << (7 - i));
    return r;
}

uint16_t reflect16(uint16_t x) {
    uint16_t r = 0;
    for (uint8_t i = 0; i < 16; ++i)
        if (x & (1u << i)) r |= (1u << (15 - i));
    return r;
}

uint16_t crc16_mcrf4xx(const uint8_t *data, uint16_t length) {
    uint16_t crc = 0xFFFF;
    for (uint16_t i = 0; i < length; i++) {
        uint8_t in = reflect8(data[i]);
        crc ^= ((uint16_t)in) << 8;
        for (uint8_t b = 0; b < 8; b++) {
            if (crc & 0x8000) crc = (crc << 1) ^ 0x1021;
            else crc <<= 1;
        }
    }
    crc = reflect16(crc);
    return crc;
}
