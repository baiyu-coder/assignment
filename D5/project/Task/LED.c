#include "LED.h"

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "APP_DATA.h"
void LED_F(void *argument)
{
while(1)
{
	ControlData_t local_copy;
	AppData_Get(&local_copy);
switch(local_copy.mode)
{
	case(MODE_ADC):
	{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_2,0);
	vTaskDelay(50);
	break;
	}
	case(MODE_MID):
	{

	HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_2);
	vTaskDelay(1000);
		
	break;
	}
	case(MODE_PC):
	{
		if(app_data.is_offline==0)
		{
		HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_2);
		vTaskDelay(200);
		}
		else
		{
		HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_2);
		vTaskDelay(100);
		}
			
	break;
	}
	
	
	
	
}

}
}