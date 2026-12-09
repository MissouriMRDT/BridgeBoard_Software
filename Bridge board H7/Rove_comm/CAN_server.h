#ifndef CAN_server_H
#define CAN_server_H

#include <stdint.h>
#include <stddef.h>
#include "stm32h7xx_hal.h"
#include "stm32h7xx_nucleo.h"

#define CAN_maxpayload 64

typedef union{
	uint32_t raw;
	struct{
		uint32_t src : 4;
		uint32_t dest : 4;
		uint32_t data_ID : 10;
		uint32_t type : 4;
		uint32_t length : 6;
		uint32_t reserved : 4;
	} header;
} CAN_ID_h;

typedef union{
	int8_t from_int8[CAN_maxpayload];
	uint8_t from_uint8[CAN_maxpayload];
	int16_t from_int16[CAN_maxpayload/2];
	uint16_t from_uint16[CAN_maxpayload/2];
	int32_t from_int32[CAN_maxpayload/4];
	uint32_t from_uint32[CAN_maxpayload/4];
	float from_float[CAN_maxpayload/4];
	double from_double[CAN_maxpayload/8];
	uint64_t from_uint64[CAN_maxpayload/8]; //for bridge board only

}CAN_payload_h;

void RC_CAN_init(FDCAN_HandleTypeDef *hfdcan1, uint8_t ID);
void RC_CAN_send(uint8_t dest, uint16_t data_ID, uint8_t length, uint8_t data_Type, CAN_payload_h payload);
void RC_CAN_Receive(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs);

#endif
