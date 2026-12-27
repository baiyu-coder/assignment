#include "MOTOR.h"

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "tim.h"
#include "APP_DATA.h"
uint8_t curr_angle=90;
void MOTER_F(void *argument)
{
	uint32_t lastwaket=xTaskGetTickCount();
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
while(1)
{
	uint8_t angle;
	ControlData_t local_copy;
	AppData_Get(&local_copy);
switch(local_copy.mode)
{
	case(MODE_ADC):
	{
	angle=local_copy.adc_angle;
	break;
	}
	case(MODE_MID):
	{
		angle=90;
	break;
	}
	case(MODE_PC):
	{
		if(app_data.is_offline==0)
		{
		angle=local_copy.adc_angle;
		}
		else

		{
		angle=90;
		}
	
	break;
	}

}
	if(angle-curr_angle>local_copy.s_step)
	{
	curr_angle+=local_copy.s_step;
	}
	else if(curr_angle-angle>local_copy.s_step)
	{
	curr_angle-=local_copy.s_step;
	}
	else
	{
	curr_angle=angle;
	}

	uint16_t crr=500+curr_angle*2000/180;
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, crr);
	vTaskDelayUntil(&lastwaket,20);
}


}