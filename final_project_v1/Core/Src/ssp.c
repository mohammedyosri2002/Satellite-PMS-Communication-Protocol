#include "ssp.h"
#include "crc.h"
#include <string.h>
#include <stdio.h>

void send_frame(uint8_t dest, uint8_t src, uint8_t cmd, uint8_t *data, uint8_t dlen) {
    uint8_t frame[FRAME_MAX_LEN];
    uint16_t idx = 0;

    frame[idx++] = FLAG_BYTE;
    frame[idx++] = dest;
    frame[idx++] = src;
    frame[idx++] = cmd;
    frame[idx++] = dlen;

    for (uint8_t i = 0; i < dlen; i++)
        frame[idx++] = data[i];

    uint16_t crc = crc16_mcrf4xx(&frame[1], 4 + dlen);
    frame[idx++] = (uint8_t)(crc & 0xFF);
    frame[idx++] = (uint8_t)((crc >> 8) & 0xFF);

    frame[idx++] = FLAG_BYTE;
    HAL_UART_Transmit(&huart2, frame, idx, HAL_MAX_DELAY);
}

void send_ack(uint8_t dest, uint8_t src, uint8_t cmd) {
    send_frame(dest, src, ACK_COMMAND, &cmd, 1);
}

void send_not_ack(uint8_t dest, uint8_t src, uint8_t cmd, const char *reason) {
#if ENABLE_DEBUG
    char msg[64];
    snprintf(msg, sizeof(msg), "ERR: %s\r\n", reason);
    HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
#endif
    send_frame(dest, src, NOT_ACK_COMMAND, &cmd, 1);
}

void process_frame(const uint8_t *frame, uint16_t length) {
    if (length < 8) {
        send_not_ack(frame[2], DESTINATION_ADDR, frame[3], "Frame too short");
        return;
    }
    if (frame[0] != FLAG_BYTE || frame[length - 1] != FLAG_BYTE) {
        send_not_ack(frame[2], DESTINATION_ADDR, frame[3], "Invalid flags");
        return;
    }

    uint8_t dest = frame[1];
    uint8_t src  = frame[2];
    uint8_t cmd  = frame[3];
    uint8_t dlen = frame[4];

    uint8_t actual_dlen = length - 8;
    if (dlen != actual_dlen) {
        send_not_ack(src, DESTINATION_ADDR, cmd, "Length mismatch");
        return;
    }
    if (dest != DESTINATION_ADDR) {
       // send_not_ack(src, DESTINATION_ADDR, cmd, "Wrong destination");
        return;
    }
    if (!(src == SRC_OBC || src == SRC_GS)) {
        send_not_ack(src, DESTINATION_ADDR, cmd, "Invalid source");
        return;
    }

    uint16_t crc_recv = (uint16_t)frame[5 + dlen] | ((uint16_t)frame[6 + dlen] << 8);
    uint16_t crc_calc = crc16_mcrf4xx(&frame[1], 4 + dlen);
    if (crc_recv != crc_calc) {
        send_not_ack(src, DESTINATION_ADDR, cmd, "CRC error");
        return;
    }

    switch (cmd) {
        case PING_COMMAND:
            send_ack(src, DESTINATION_ADDR, cmd);
            break;

        case SWITCH_ON_COMMAND:
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, GPIO_PIN_SET);
            send_ack(src, DESTINATION_ADDR, cmd);
            break;

        case SWITCH_OFF_COMMAND:
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, GPIO_PIN_RESET);
            send_ack(src, DESTINATION_ADDR, cmd);
            break;

        case GET_TELEMETRY_COMMAND: {
            uint8_t payload[16 * 2];
            for (int i = 0; i < 16; i++) {
                payload[i*2]   = (uint8_t)(adcValues[i] & 0xFF);
                payload[i*2+1] = (uint8_t)((adcValues[i] >> 8) & 0xFF);
            }
            send_frame(src, DESTINATION_ADDR, GET_TELEMETRY_COMMAND, payload, sizeof(payload));
            break;
        }

        default:
            send_not_ack(src, DESTINATION_ADDR, cmd, "Unknown command");
            break;
    }
}

void uart_rx_handler(uint8_t rx_byte) {
    static uint8_t rx_buffer[FRAME_MAX_LEN];
    static uint16_t rx_index = 0;
    static uint8_t receiving_frame = 0;

    if (!receiving_frame) {
        if (rx_byte == FLAG_BYTE) {
            receiving_frame = 1;
            rx_index = 0;
            rx_buffer[rx_index++] = rx_byte;
        }
    } else {
        if (rx_index < FRAME_MAX_LEN) {
            rx_buffer[rx_index++] = rx_byte;
        }
        if (rx_byte == FLAG_BYTE && rx_index > 1) {
            process_frame(rx_buffer, rx_index);
            receiving_frame = 0;
            rx_index = 0;
        }
    }
}

