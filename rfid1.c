#include <string.h>
#include<lpc21xx.h>
#include<string.h>
#define ledgreen 1<<3
#define ledred 1<<4

#include"pwm.h"
#include "uart.h"
#include"lcddriver.h"
#define MAX_STUDENT 5
#include "gsm.h"
unsigned char rfid_check(char *tag, char *card);
unsigned char rfid_read(char *tag);
void display_count(void);
char tag[11];
unsigned int count=0;
char s1[]="26001EDCE7";
char s2[]="0600670ECF";
char s3[]="060067A7DD";
char s4[]="0600031D94";
char s5[]="06003B4E2E";
unsigned char status[5]={0,0,0,0,0};
void display_count(void)
{
lcd_command(0x01);
delay(2);
lcd_str("count:");
lcd_gotoxy(1,0);
lcd_integer(count);
 }
 int main()
 {
 PINSEL0|=0;
 IODIR0|=ledgreen|ledred;
 lcd_init();
 uart_config();
 uart1_config();
 pwm_init();
 lcd_command(0x01);
 lcd_str("Room occupancy counter");
 delay(1500);
 lcd_command(0X01);
 lcd_str("scan your card");
 uart1_str("AT\r\n");
 delay(500);
 uart1_str("AT+CMGF=1\r\n");
 delay(500);
 uart1_str("AT+CNMI=2,2,0,0,0\r\n");
 delay(500);
 uart1_str("AT+CMGS=\"+919360955007\"\r\n");
 delay(500);
 uart1_str("RFID IS READY TO SCAN");
 delay(2);
 uart1_tx(0X1A);
 delay1(5);

 while(1)
 {
 if(rfid_read(tag))
 {
 if(strcmp(tag,s1)==0)
 {
 lcd_command(0x01);
 lcd_str("student1");
 delay(1500);
 if(status[0]==0)
 {
 
 status[0]=1;
 count++;
 IOSET0=ledgreen;
 servo_open();
 delay1(2);
 servo_close();
 IOCLR0=ledgreen;
 }
 else{
 IOSET0=ledgreen;
 servo_open(); 
 delay1(2);
 servo_close();
 IOCLR0=ledgreen;
 status[0]=0;
 
 if(count>0)
 count--;
 }
 }
 
 
 
  else if(strcmp(tag,s2)==0)
 {
 lcd_command(0x01);
 lcd_str("student2");
 delay(1500);
 if(status[1]==0)
 {
 
 status[1]=1;
 count++;
 IOSET0=ledgreen;
 servo_open();
 delay1(2);
 servo_close();
 IOCLR0=ledgreen;
 }
 else{
 IOSET0=ledgreen;
 servo_open(); 
 delay1(2);
 servo_close();
 IOCLR0=ledgreen;
 
 status[1]=0;
 
 if(count>0)
 count--;
 }
 }
 
 
 
 else if(strcmp(tag,s3)==0)
 {
 lcd_command(0x01);
 lcd_str("student3");
 delay(1500);
 if(status[2]==0)
 {
 
 status[2]=1;
 count++;
 IOSET0=ledgreen;
 servo_open();
 delay1(2);
 servo_close();
 IOCLR0=ledgreen;
 }
 else{
 IOSET0=ledgreen;
 servo_open();
 delay1(2);
 servo_close();
 IOCLR0=ledgreen;
 
 status[2]=0;
 
 if(count>0)
 count--;
 }
 }
 
 
 else if(strcmp(tag,s4)==0)
 {
 lcd_command(0x01);
 lcd_str("student4");
 delay(1500);
 if(status[3]==0)
 {
 
 status[3]=1;
 count++;
 IOSET0=ledgreen;
 servo_open();
 delay1(2);
 servo_close();
 IOCLR0=ledgreen;
 }
 else{
 IOSET0=ledgreen;
 servo_open();
 delay1(2);
 servo_close();
 IOCLR0=ledgreen;
 
 status[3]=0;
 
 if(count>0)
 count--;
 }
 }
 
 else if(strcmp(tag,s5)==0)
 {
 lcd_command(0x01);
 lcd_str("student5");
 delay(1500);
 if(status[4]==0)
 {
 
 status[4]=1;
 count++;
 IOSET0=ledgreen;
 servo_open();
 delay1(2);
 servo_close();
 IOCLR0=ledgreen;
 }
 else
 {
 IOSET0=ledgreen;
 servo_open();
 delay1(2);
 servo_close();
 IOCLR0=ledgreen;
 
 status[4]=0;
 if(count>0)
 count--;
 }
 }
 
 
 else{
 lcd_command(0x01);
 lcd_str("Invalid");
 IOSET0=ledred;
 delay1(2);
 IOCLR0=ledred;
 delay(1500);
 }
 }
 display_count();
 delay(1500);
 lcd_command(0x01);
 lcd_str("scancard");
 if(count>=MAX_STUDENT)
 {

 uart1_str("AT+CMGS=\"+919360955007\"\r\n");
 delay(1500);
 uart1_str("classroom full");
 delay(1500);
 uart1_tx(0X1A);
 delay1(2);
 }
 }
 
 
 }
 
unsigned char rfid_read(char *tag)
{
    unsigned char i;
    uart_rx();

	for(i=0;i<10;i++)
	{
	tag[i]=uart_rx();	   
	}

	tag[11]='\0';
	uart_rx();


    return 1;
}
unsigned char rfid_check(char *tag, char *card)
{
    if(strcmp(tag, card) == 0)
        return 1;
    else
        return 0;
}

