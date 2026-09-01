#include<lpc21xx.h>
#include "header.h"

void uart0_init(unsigned int baud)
{
int pclk,res = 0;
	
if(VPBDIV == 0)
	pclk = 15000000;// 60/4
else if(VPBDIV == 1)
	pclk = 60000000;// 60/1
else if(VPBDIV == 2)
	pclk = 30000000;// 60/2

res = pclk/(16*baud);
PINSEL0 |= 0x05; //Tx and Rx
U0LCR = 0x83; //unlock baud rate
U0DLL = (res & 0xff);//lower 8bit data //divisor latch least
U0DLM = ((res>>8)&0xff);//higher 8bit data //divisor latch most
U0LCR = 0x03;//lock baud rate
}

#define THRE ((U0LSR>>5)&1) //transmit data using THRE flag
void uart0_tx(unsigned char data)
{
U0THR = data;
while(THRE==0);
}

#define RDR (U0LSR&1) // recieve data ready flag
unsigned char uart0_rx(void)
{
while(RDR == 0); //wait until data recive
return U0RBR; //read recive buffer data
}

void uart0_str(char *ptr)
{
while(*ptr!=0)
{
uart0_tx(*ptr);
	ptr++;
}
}

void uart0_bin(int num)
{
int pos,temp;
	for(pos=7;pos>=0;pos--)
	{
	temp = num>>pos&1;
		uart0_tx(temp+48);
	}
}	

//-------------interrupt---------------------//
int c1=0;
void eint_handler(void) __irq
{
c1++;
//
EXTINT = 1;//event flag clear
VICVectAddr = 0;//finish interrupt
}

void conf_vic_eint0(void)
{
PINSEL1 = 1;//p0.16
EXTMODE = 1;//edge trigger
EXTPOLAR = 0;//active low
VICIntSelect = 1;//all int are irq
VICVectCntl0 = 14|(1<<5);//slot
VICVectAddr0 = (unsigned int)eint_handler;//call isr
VICIntEnable = (1<<14);	
}

void adc_init(void)
{
PINSEL1 = 0x15400000;
ADCR = 0x00200400;	
}

unsigned int adc_read(unsigned char num)
{
unsigned result;
ADDR |= (1<<num);
ADCR |= 1<<24;
while(((ADDR>>31)&1)==0);
ADCR |= 1<<24;
ADCR ^= (1<<num);
result = (ADDR>>6)&0x3ff;
return result;	
}
//----------------------------lcd_4 bit driver--------------

void lcd_data(unsigned char data)
{
//Higher nibble
IOCLR1 = 0xFE<<16;
IOSET1 = (data & 0xF0)<<16;
IOSET1 = 1<<17; //rs = 1
IOCLR1 = 1<<18; //rw = 0
IOSET1 = 1<<19; //EN = 1
delay_ms(2);
IOCLR1 = 1<<19; //EN = 0

//lower nibble
IOCLR1 = 0xFE<<16;
IOSET1 = (data & 0x0F)<<20;
IOSET1 = 1<<17; //rs = 1
IOCLR1 = 1<<18; //rw = 0
IOSET1 = 1<<19; //EN = 1
delay_ms(2);
IOCLR1 = 1<<19; //EN = 0
}

void lcd_cmd(unsigned int cmd)
{
//higher 4bit
IOCLR1 = 0xFE<<16;
IOSET1 = (cmd & 0xF0)<<16;
IOCLR1 = 1<<17;//rs=0
IOCLR1 = 1<<18;
IOSET1 = 1<<19;
delay_ms(2);
IOCLR1 = 1<<19;

//lower 4bit
IOCLR1 = 0xFE<<16;
IOSET1 = (cmd & 0x0F)<<20;
IOCLR1 = 1<<17;
IOCLR1 = 1<<18;
IOSET1 = 1<<19;
delay_ms(2);
IOCLR1 = 1<<19;
}

void lcd_init(void)
{
IODIR1 = 0xFE<<16;
PINSEL2 = 0x0;	
lcd_cmd(0x02);// lcd 4 bit mode
lcd_cmd(0x28);// 4bit 2 line
lcd_cmd(0x0E);// display on, cursor on	
lcd_cmd(0x01);// clear lcd display
}

void lcd_str(char *ptr)
{
while(*ptr!=0)
{
lcd_data(*ptr);
	ptr++;
}
}
