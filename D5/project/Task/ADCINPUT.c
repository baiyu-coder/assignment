#include "ADCINPUT.h"

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "APP_DATA.h"

extern osThreadId_t MOTORHandle;
extern osTimerId_t safeguardHandle;
void ADC_F(void *argument)
{
HAL_ADCEx_Calibration_Start(&hadc1);
uint8_t lastbutton=1,button=1;
while(1)
{
HAL_ADC_Start(&hadc1);
HAL_ADC_PollForConversion(&hadc1,10);
uint16_t raw=HAL_ADC_GetValue(&hadc1);

AppData_SetManualAngle(raw*180/4096);
lastbutton=button;
button=	HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_12);
if(button==0&&lastbutton==1)
{
vTaskDelay(20);
if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_12)==0)
{
ControlData_t local_copy;
AppData_Get(&local_copy);
switch(local_copy.mode)
{
	case(MODE_ADC):
	{
	osTimerStart(safeguardHandle,1000);
	AppData_Setoffline(0);
	AppData_SetMode(MODE_PC);
	break;
	}
	case(MODE_MID):
	{
	AppData_SetMode(MODE_ADC);
	break;
	}
	case(MODE_PC):
	{
	osTimerStop(safeguardHandle);
	AppData_Setoffline(0);
	AppData_SetMode(MODE_MID);
	break;
	}

}
}
}
vTaskDelay(25);
}
}