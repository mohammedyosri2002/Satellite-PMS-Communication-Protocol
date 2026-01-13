/*
 * crc.h
 *
 *  Created on: Aug 12, 2025
 *      Author: MG Magic
 */

#ifndef INC_CRC_H_
#define INC_CRC_H_
#include <stdint.h>

/* Reflect helpers */
uint8_t reflect8(uint8_t b);
uint16_t reflect16(uint16_t x);

/* CRC-16/MCRF4XX Calculation */
uint16_t crc16_mcrf4xx(const uint8_t *data, uint16_t length);


#endif /* INC_CRC_H_ */
