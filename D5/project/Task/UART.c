#include "UART.h"

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "CRCs.h"
#include "usart.h"
#include "APP_DATA.h"

extern osMessageQueueId_t UART_BUFHandle;
extern osThreadId_t MOTORHandle;
extern osTimerId_t safeguardHandle;
uint8_t buf0;
void UART_F(void *argument)
{
	uint8_t cnt=0;
	uint8_t buf[3];
HAL_UART_Receive_IT(&huart1,&buf0,1);
	
while(1)
{
osMessageQueueGet(UART_BUFHandle,&buf[cnt],0,osWaitForever);
cnt++;
if(cnt==3)
{
	cnt=0;
	if(buf[0]==0xA5&&CRC08_Verify(buf,3)==1)
	{
	AppData_SetPcAngle(buf[1]);
	HAL_UART_Transmit(&huart1,&buf[1],1,10);
	osTimerStart(safeguardHandle,1000);
	AppData_Setoffline(0);
	}
	else if(buf[0]==0xA4&&CRC08_Verify(buf,3)==1)
	{
	AppData_SetStep(buf[1]);
	HAL_UART_Transmit(&huart1,&buf[1],1,10);
	}
}

}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

HAL_UART_Receive_IT(&huart1,&buf0,1);
osMessageQueuePut(UART_BUFHandle, &buf0, 0, 0);


}
void safeguardCallback(void *argument)
{
AppData_Setoffline(1);
}