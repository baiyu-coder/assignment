#include "bsp_can.h"


extern CAN_HandleTypeDef hcan;
uint8_t can_rx_data[8];
volatile uint8_t can_rx_flag = 0;

CAN_RxHeaderTypeDef rx_header;

void can_filter_init(uint16_t ad)
{
	CAN_FilterTypeDef can_filter_st={0};
	can_filter_st.FilterActivation= ENABLE;
	can_filter_st.FilterBank= 0;
	can_filter_st.FilterFIFOAssignment= CAN_RX_FIFO0;
	can_filter_st.FilterIdHigh=(ad<<5);
	can_filter_st.FilterIdLow=0x0000;
	can_filter_st.FilterMaskIdHigh=(0xFFE0);
	can_filter_st.FilterMaskIdLow=(0x0000);
	can_filter_st.FilterMode= CAN_FILTERMODE_IDMASK;
	can_filter_st.FilterScale= CAN_FILTERSCALE_32BIT;
	can_filter_st.SlaveStartFilterBank = 14;//......
	HAL_CAN_ConfigFilter(&hcan,&can_filter_st);
}

void can_send(uint16_t id,uint8_t *tx_buf,uint8_t n)
{
	CAN_TxHeaderTypeDef  tx={0};
	tx.StdId=id;
	tx.ExtId=0;
	tx.IDE=CAN_ID_STD;
	tx.RTR=CAN_RTR_DATA;
	tx.DLC=n;
	uint32_t meiyong;
	HAL_CAN_AddTxMessage(&hcan,&tx,tx_buf,&meiyong);

}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
	CAN_RxHeaderTypeDef rx={0};
	uint8_t data[8]={0};
	uint8_t i;
	HAL_CAN_GetRxMessage(hcan,CAN_RX_FIFO0,&rx,data);
	for(i=0;i<8;i++)
	can_rx_data[i]=data[i];
	can_rx_flag=1;
}







