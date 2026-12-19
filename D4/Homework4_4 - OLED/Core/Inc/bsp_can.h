#ifndef __BSP_CAN_H
#define __BSP_CAN_H

#include "main.h"
extern uint8_t can_rx_data[8];
extern volatile uint8_t can_rx_flag;
void can_filter_init(uint16_t ad);
void can_send(uint16_t id,uint8_t *tx_buf,uint8_t n);
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);

#endif

