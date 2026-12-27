#ifndef __APP_DATA_H
#define __APP_DATA_H



#include "stdint.h"


typedef enum{
	MODE_PC=0,
	MODE_ADC,
	MODE_MID
}Workmode_t;
typedef struct{
	Workmode_t mode;
	uint16_t adc_angle;
	uint16_t pc_angle;
	uint16_t is_offline;
	uint16_t s_step;
	
} ControlData_t;
extern volatile ControlData_t app_data;

void AppData_Get(ControlData_t *local_copy);

void AppData_SetMode(Workmode_t new_mode);

  
void AppData_SetManualAngle(uint8_t angle);

void AppData_SetPcAngle(uint8_t angle);
void AppData_Setoffline(uint8_t val);
void AppData_SetStep(uint8_t val);
#endif


