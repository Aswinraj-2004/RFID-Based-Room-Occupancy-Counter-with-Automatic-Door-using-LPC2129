#include<lpc21xx.h>
void uart1_config(void);
void uart1_tx(unsigned char d);
unsigned char uart1_rx(void);
void uart1_str(unsigned char* s);
void uart1_config(void){
PINSEL0 |= (1<<16) | (1<<18);
U1LCR=0X83;
U1DLL=97;
U1DLM=0;
U1LCR=0X03;
}
void uart1_tx(unsigned char d){
while(((U1LSR>>5)&1)==0);
		U1THR=d;
		}
void uart1_str(unsigned char* s){
while(*s){
uart1_tx(*s++);
}
}
unsigned char uart1_rx(void){
while(((U1LSR>>0)&1)==0);
	return U1RBR;
	}
