#include<lpc21xx.h>
void pwm_init()
{
PINSEL0|=(2<<14);
PWMMR0=300000-1;
PWMMR2=15000;
PWMMCR=0X02;
PWMPCR=1<<10;
PWMLER=(1<<0)|(1<<2);
PWMTCR=0X09;
}

void servo_open()
{
PWMMR2=30000;
PWMLER=(1<<2);
//delay1(5);
}

void servo_close()
{
PWMMR2=15000;
PWMLER=(1<<2);
}


