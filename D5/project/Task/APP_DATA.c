
#include "APP_DATA.h"
#include "cmsis_os.h"
volatile ControlData_t app_data=
{
.mode=MODE_MID,
.pc_angle=90,
.adc_angle=90,
.is_offline=0,
.s_step=4
};



extern osMutexId_t datamutexHandle;



void AppData_Get(ControlData_t *local_copy)
{
if (osMutexAcquire(datamutexHandle, 10) == osOK)
{
	*local_copy=app_data;
    osMutexRelease(datamutexHandle);
}


}
	
void AppData_SetMode(Workmode_t new_mode)
	{
	if (osMutexAcquire(datamutexHandle, 10) == osOK)
{
	app_data.mode= new_mode;
    osMutexRelease(datamutexHandle);
}
	}

  
void AppData_SetManualAngle(uint8_t angle)
	{
	if (osMutexAcquire(datamutexHandle, 10) == osOK)
{
	app_data.adc_angle= angle;
    osMutexRelease(datamutexHandle);
}
	}

  
void AppData_SetPcAngle(uint8_t angle)
	
	{
	if (osMutexAcquire(datamutexHandle, 10) == osOK)
{
	app_data.pc_angle= angle;
    osMutexRelease(datamutexHandle);
}
	
	}
void AppData_Setoffline(uint8_t val)
	
	{
	if (osMutexAcquire(datamutexHandle, 10) == osOK)
{
	app_data.is_offline= val;
    osMutexRelease(datamutexHandle);
}
	
	}
void AppData_SetStep(uint8_t val)
	
	{
	if (osMutexAcquire(datamutexHandle, 10) == osOK)
{
	app_data.s_step= val;
    osMutexRelease(datamutexHandle);
}
	
	}


