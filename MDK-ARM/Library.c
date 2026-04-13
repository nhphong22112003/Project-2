#include "library.h"
#include "DS3231.h"
#include "CLCD_I2C.h"
#include "stdio.h"
#include "string.h"
#include "BUTTON.h"
#include "main.h"
extern DS3231_Name DS3231;
extern CLCD_I2C_Name LCD1;
extern BUTTON_Name BUTTON1;
extern BUTTON_Name BUTTON2;
extern BUTTON_Name BUTTON3;
extern BUTTON_Name BUTTON4;
extern ADC_HandleTypeDef hadc1;

int hour;
int min;
int sec;
int day;
int date;
int month;
int year;
int hourwater;
int minwater;
int secwater;
int duration_hour;
int duration_min;
int duration_sec;

int hum_a=65;
float hum=0;
float hum_tb=0;
int hum_im=0;

char string[20];
char chedo[20];
char do_am[20];

uint8_t flag=0;
uint8_t status=0;
uint8_t time_status1=1;
uint8_t time_status2=1;
uint8_t time_status3=1;
uint8_t mode=1;
uint8_t mode_1=0;
uint8_t mode_2=0;
uint8_t mode_3=0;
uint8_t mode_3_1=0;

BUTTON_STATE button_status1;
BUTTON_STATE button_status2;
BUTTON_STATE button_status3;
BUTTON_STATE button_status4;
uint8_t sttbom =0;

float map(float x, float inmin, float inmax, float outmin, float outmax)
{
	return (x - inmin)*(outmax-outmin)/(inmax-inmin)+outmin;
}

void delay_ms(uint32_t ms)
{
	uint32_t start_time=HAL_GetTick();
	while((HAL_GetTick()-start_time)<ms){}
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
		/* Prevent unused argument(s) compilation warning */
		UNUSED(hadc);
		if(hadc->Instance == ADC1) 
		{
			static uint8_t i = 0;
			for(i = 0; i < 30; i++) 
			{
				hum += HAL_ADC_GetValue(&hadc1);
			}
			hum_tb = hum/30;
			hum = 0;
			
			hum_tb = map(hum_tb,0,4095,100,0);
		}
}

void manhinhchedo(void)
{
	CLCD_I2C_SetCursor(&LCD1,0,0);
	sprintf(string, "------MENU------");
	CLCD_I2C_WriteString(&LCD1,string);
	if(mode==1)
	{
		CLCD_I2C_SetCursor(&LCD1,0,1);
		sprintf(chedo, "->CD1  CD2  CD3");
		CLCD_I2C_WriteString(&LCD1,chedo);
	}
	else if(mode==2)
	{
		CLCD_I2C_SetCursor(&LCD1,0,1);
		sprintf(chedo, "  CD1->CD2  CD3");
		CLCD_I2C_WriteString(&LCD1,chedo);
	}
	else if(mode==3)
	{
		CLCD_I2C_SetCursor(&LCD1,0,1);
		sprintf(chedo, "  CD1  CD2->CD3");
		CLCD_I2C_WriteString(&LCD1,chedo);
	}
}

void manhinh1(void)
{
	hour = DS3231.Hour;
	min = DS3231.Min;
	sec = DS3231.Sec;
	CLCD_I2C_SetCursor(&LCD1,0,0);
	sprintf(string, "%02d:", hour);
	CLCD_I2C_WriteString(&LCD1,string);
	sprintf(string, "%02d:", min);
	CLCD_I2C_WriteString(&LCD1, string);
	sprintf(string, "%02d        ", sec);
	CLCD_I2C_WriteString(&LCD1,string);
//	CLCD_I2C_SetCursor(&LCD1, 0, 1);
//	sprintf(string, "Thu:%hhu.", DS3231.Day);
//	CLCD_I2C_WriteString(&LCD1, string);
//	sprintf(string, "%hhu/", DS3231.Date);
//	CLCD_I2C_WriteString(&LCD1, string);
//	sprintf(string, "%hhu/", DS3231.Month);
//	CLCD_I2C_WriteString(&LCD1, string);
//	sprintf(string, "%hhu", DS3231.Year);
//	CLCD_I2C_WriteString(&LCD1, string);
	if(time_status1==1)
	{
		CLCD_I2C_SetCursor(&LCD1, 0, 1);
		CLCD_I2C_WriteString(&LCD1, "THAY DOI:GIO   ");
	}
	else if(time_status1==2)
	{
		CLCD_I2C_SetCursor(&LCD1, 0, 1);
		CLCD_I2C_WriteString(&LCD1, "THAY DOI:PHUT  ");
	}
	else if(time_status1==3)
	{
		CLCD_I2C_SetCursor(&LCD1, 0, 1);
		CLCD_I2C_WriteString(&LCD1, "THAY DOI:GIAY  ");
	}
}

void manhinh2(void)
{
	CLCD_I2C_SetCursor(&LCD1,0,1);
	sprintf(string, "%02d:", hourwater);
	CLCD_I2C_WriteString(&LCD1,string);
	sprintf(string, "%02d:", minwater);
	CLCD_I2C_WriteString(&LCD1, string);
	sprintf(string, "%02d        ",secwater);
	CLCD_I2C_WriteString(&LCD1,string);
	if(time_status2==1)
	{
		CLCD_I2C_SetCursor(&LCD1,0,0);
		CLCD_I2C_WriteString(&LCD1,"ALARM:GIO       ");
	}
	else if(time_status2==2)
	{
		CLCD_I2C_SetCursor(&LCD1,0,0);
		CLCD_I2C_WriteString(&LCD1,"ALARM:PHUT      ");
	}
	else if(time_status2==3)
	{
		CLCD_I2C_SetCursor(&LCD1,0,0);
		CLCD_I2C_WriteString(&LCD1,"ALARM:GIAY      ");
	}
}

void manhinh3(void)
{
	CLCD_I2C_SetCursor(&LCD1,0,1);
	sprintf(string, "%02d:", duration_hour);
	CLCD_I2C_WriteString(&LCD1,string);
	sprintf(string, "%02d:", duration_min);
	CLCD_I2C_WriteString(&LCD1, string);
	sprintf(string, "%02d        ",duration_sec);
	CLCD_I2C_WriteString(&LCD1,string);
	if(time_status3==1)
	{
		CLCD_I2C_SetCursor(&LCD1,0,0);
		CLCD_I2C_WriteString(&LCD1,"DURA_TIME:GIO   ");
	}
	else if(time_status3==2)
	{
		CLCD_I2C_SetCursor(&LCD1,0,0);
		CLCD_I2C_WriteString(&LCD1,"DURA_TIME:PHUT  ");
	}
	else if(time_status3==3)
	{
		CLCD_I2C_SetCursor(&LCD1,0,0);
		CLCD_I2C_WriteString(&LCD1,"DURA_TIME:GIAY  ");
	}
}

void manhinhchedo2(void)
{
	CLCD_I2C_SetCursor(&LCD1,0,0);
	CLCD_I2C_WriteString(&LCD1,"TUOI THEO DO AM ");
	CLCD_I2C_SetCursor(&LCD1,0,1);
	sprintf(string, "DO AM:%.2f%%     ",hum_tb);
	CLCD_I2C_WriteString(&LCD1,string);
	delay_ms(300);
}

void manhinhchedo21(void)
{
	if(hum_im==0)
	{
		CLCD_I2C_SetCursor(&LCD1,0,0);
		sprintf(string,"SET DO AM:%.2d%%   ",hum_a);
		CLCD_I2C_WriteString(&LCD1,string);
		CLCD_I2C_SetCursor(&LCD1,0,1);
		CLCD_I2C_WriteString(&LCD1,"THAY DOI: DON VI                ");
	}
	
	else if(hum_im==1)
	{
		CLCD_I2C_SetCursor(&LCD1,0,0);
		sprintf(string,"SET DO AM:%.2d%%   ",hum_a);
		CLCD_I2C_WriteString(&LCD1,string);
		CLCD_I2C_SetCursor(&LCD1,0,1);
		CLCD_I2C_WriteString(&LCD1,"THAY DOI: CHUC                ");
	}
}

void manhinhchedo3(void)
{
  CLCD_I2C_SetCursor(&LCD1,0,0);
	CLCD_I2C_WriteString(&LCD1,"TUOI BANG TAY   ");
	if(mode_3_1==0)
	{
		CLCD_I2C_SetCursor(&LCD1,0,1);
		CLCD_I2C_WriteString(&LCD1,"->BAT   TAT     ");
	}
	else if(mode_3_1==1)
	{
		CLCD_I2C_SetCursor(&LCD1,0,1);
		CLCD_I2C_WriteString(&LCD1,"  BAT ->TAT     ");
	}
}

void getdatabutton(void)
{
	button_status1 = BUTTON_Read(&BUTTON1);
	button_status2 = BUTTON_Read(&BUTTON2);
	button_status3 = BUTTON_Read(&BUTTON3);
	button_status4 = BUTTON_Read(&BUTTON4);
	if(button_status1 == SINGLE_CLICK && status == 0) 
	{
    mode++;
    if(mode>3) mode = 1;
    button_status1 = 0; 
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET){};
		delay_ms(20);
	} 
	else if(button_status4 == SINGLE_CLICK) 
	{
		if(mode == 1) {
				status = 1;
		} else if(mode == 2) {
				status = 10;
				mode_2=1;
		} else if(mode == 3) {
				status = 11;
				mode_3=1;
		}
		button_status4 = 0;  
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_3)==GPIO_PIN_RESET){};
		delay_ms(20);
	} 
	else if(button_status4 == LONGCLICK_1S) {
		status = 0;
		mode = 1;
		button_status4 = 0;  
		mode_2=0;
		mode_3=0;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_3)==GPIO_PIN_RESET){};
		delay_ms(20);
	}

	if(button_status1==SINGLE_CLICK && status==1)
	{
		time_status1++;
		if(time_status1>3){time_status1=1;}
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	else if(button_status2==SINGLE_CLICK && status==1)
	{
		status=2;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	else if(button_status3==SINGLE_CLICK && status==1)
	{
		status=3;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	
	else if(button_status1==LONGCLICK_1S && status==1)
	{
		status=4;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	else if(button_status1==SINGLE_CLICK && status==4)
	{
		time_status2++;
		if(time_status2>3){time_status2=1;}
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	else if(button_status2==SINGLE_CLICK && status==4)
	{
		status=5;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	else if(button_status3==SINGLE_CLICK && status==4)
	{
		status=6;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	
	else if(button_status1==LONGCLICK_1S && status==4)
	{
		status=7;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	else if(button_status1==SINGLE_CLICK && status==7)
	{
		time_status3++;
		if(time_status3>3){time_status3=1;}
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET){};
		delay_ms(20);
		
	}
	else if(button_status2==SINGLE_CLICK && status==7)
	{
		status=8;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	else if(button_status3==SINGLE_CLICK && status==7)
	{
		status=9;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	
	else if(button_status1==LONGCLICK_1S && status==7)
	{
		status=1;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	
//	else if(button_status1==DOUBLE_CLICK)
//	{
//		mode++;
//		if(mode>=3){mode=0;}
//		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1)==GPIO_PIN_RESET){};
//		delay_ms(20);
//	}
	
	else if(button_status4==LONGCLICK_1S)
	{
		status=0;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_3)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	
	else if(button_status1==LONGCLICK_1S && status==10)
	{
		status=12;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	
	else if(button_status1==LONGCLICK_1S && status==12)
	{
		status=10;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	
	else if(button_status1==SINGLE_CLICK && status==12)
	{
		hum_im++;
		if(hum_im>1){hum_im=0;}
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	
	else if(button_status2==SINGLE_CLICK && status==12)
	{
		status=13;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	
	else if(button_status3==SINGLE_CLICK && status==12)
	{
		status=14;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2)==GPIO_PIN_RESET){};
		delay_ms(20);
	}
	
	else if(button_status1==SINGLE_CLICK && status == 11)
	{
		mode_3_1++;
		if(mode_3_1>1) mode_3_1=0;
	}
}
	
void tangthoigian(void)
{
	if(status == 2)
	{
		if(time_status1==1)
		{
			hour++;
			if(hour>=24){hour=0;}
			DS3231_SetTime(&DS3231,hour,min,sec);
		}
		else if(time_status1==2)
		{
			min++;
			if(min>=60){min=0;}
			DS3231_SetTime(&DS3231,hour,min,sec);
		}
		else if(time_status1==3)
		{
			sec++;
			if(sec>=60){sec=0;}
			DS3231_SetTime(&DS3231,hour,min,sec);
		}
	}
	
	else if(status == 5)
	{
		if(time_status2==1)
		{
			hourwater++;
			if(hourwater>=24){hourwater=0;}
		}
		else if(time_status2==2)
		{
			minwater++;
			if(minwater>=60){minwater=0;}
		}
		else if(time_status2==3)
		{
			secwater++;
			if(secwater>=60){secwater=0;}
		}
	}
	
	else if(status == 8)
	{
		if(time_status3==1)
		{
			duration_hour++;
			if(duration_hour>=24){duration_hour=0;}
		}
		else if(time_status3==2)
		{
			duration_min++;
			if(duration_min>=60){duration_min=0;}
		}
		else if(time_status2==3)
		{
			duration_sec++;
			if(duration_sec>=60){duration_sec=0;}
		}
	}
}

void giamthoigian()
{
	if(status == 3)
	{
		if(time_status1==1)
		{
			hour--;
			if(hour<=-1){hour=23;}
			DS3231_SetTime(&DS3231,hour,min,sec);
		}
		else if(time_status1==2)
		{
			min--;
			if(min<=-1){min=59;}
			DS3231_SetTime(&DS3231,hour,min,sec);
		}
		else if(time_status1==3)
		{
			sec--;
			if(sec<=-1){sec=59;}
			DS3231_SetTime(&DS3231,hour,min,sec);
		}
	}
	
	else if(status == 6)
	{
		if(time_status2==1)
		{
			hourwater--;
			if(hourwater<=-1){hourwater=23;}
		}
		else if(time_status2==2)
		{
			minwater--;
			if(minwater<=-1){minwater=59;}
		}
		else if(time_status2==3)
		{
			secwater--;
			if(secwater<=-1){secwater=59;}
		}
	}
	
	else if(status == 9)
	{
		if(time_status3==1)
		{
			duration_hour--;
			if(duration_hour<=-1){duration_hour=23;}
		}
		else if(time_status3==2)
		{
			duration_min--;
			if(duration_min<=-1){duration_min=59;}
		}
		else if(time_status3==3)
		{
			duration_sec--;
			if(duration_sec<=-1){duration_sec=59;}
		}	
	}
}

void tangdoam()
{
	if(status==13)
	{
		if(hum_im==0)
		{
			hum_a++;
		}
		else if(hum_im==1)
		{
			hum_a+=10;
		}
	}
}

void giamdoam()
{
	if(status==14)
	{
		if(hum_im==0)
		{
			hum_a--;
			if(hum_a<0) hum_a=0;
		}
		else if(hum_im==1)
		{
			hum_a-=10;
			if(hum_a<0) hum_a=0;
		}
	}
}

void tuoinuoc(void)
{
	hour = DS3231.Hour;
	min = DS3231.Min;
	sec = DS3231.Sec;
	switch(mode)
	{
		case 1:
		if(hour == hourwater && min == minwater)
		{
			sttbom = 0;
		}
		else
		{
			sttbom = 1;
		}
		if(hour < (hourwater + duration_hour) && min < (minwater + duration_min))
		{
			sttbom = 0;
		}
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, sttbom);
		break;
		
		case 2:
		if(mode_2==1)
		{
			if(hum_tb<hum_a)
			{
				HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, 0);
			}
			else 
			{
				HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, 1);
			}
		}
		else if(mode_2==0)
		{
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, 1);
		}
		break;
		
		case 3:
		if(mode_3==1)
		{
			if(mode_3_1==0)
			{
				HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, 0);
			}
			else if(mode_3_1==1)
			{
				HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, 1);
			}
		}
		else if(mode_3==0)
		{
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, 1);
		}
		break;
			
		default:
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, 1);
		break;
	}
}
	
void hienthi()
{
	switch(status)
	{
		case 0:
			manhinhchedo();
			break;
		case 1:
			manhinh1();
			break;
		case 2:
			tangthoigian();
			status=1;
			break;
		case 3:
			giamthoigian();
			status=1;
			break;
		case 4:
			manhinh2();
			break;
		case 5:
			tangthoigian();
			status=4;
			break;
		case 6:
			giamthoigian();
			status=4;
			break;
		case 7:
			manhinh3();
			break;
		case 8:
			tangthoigian();
			status=7;
			break;
		case 9:
			giamthoigian();
			status=7;
			break;
		case 10:
			manhinhchedo2();
			break;
		case 11:
			manhinhchedo3();
			break;
		case 12:
			manhinhchedo21();
			break;
		case 13:
			tangdoam();
			status=12;
			break;
		case 14:
			giamdoam();
			status=12;
			break;
		default:
			break;
	}
}
