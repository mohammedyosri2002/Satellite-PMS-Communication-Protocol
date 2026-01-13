/*
 *  ssp.h
 *
 *  Created on: Aug 12, 2025
 *      Author: MG Magic
 */

#ifndef INC__SSP_H_
#define INC__SSP_H_



#include <stdint.h>
#include "main.h"

#define DESTINATION_ADDR    0x03
#define FLAG_BYTE           0xC0
#define FRAME_MAX_LEN       256
#define PING_COMMAND        0x00
#define ACK_COMMAND         0x02
#define NOT_ACK_COMMAND     0x03
#define SWITCH_ON_COMMAND   0x04
#define SWITCH_OFF_COMMAND  0x05
#define SRC_OBC             0x01
#define SRC_GS              0x02
#define GET_TELEMETRY_COMMAND  0x06
#define ENABLE_DEBUG        0

extern UART_HandleTypeDef huart2;
extern uint16_t adcValues[16];

/* Send / Receive Functions */
void send_frame(uint8_t dest, uint8_t src, uint8_t cmd, uint8_t *data, uint8_t dlen);
void send_ack(uint8_t dest, uint8_t src, uint8_t cmd);
void send_not_ack(uint8_t dest, uint8_t src, uint8_t cmd, const char *reason);
void process_frame(const uint8_t *frame, uint16_t length);
void uart_rx_handler(uint8_t rx_byte);


#endif /* INC__SSP_H_ */
