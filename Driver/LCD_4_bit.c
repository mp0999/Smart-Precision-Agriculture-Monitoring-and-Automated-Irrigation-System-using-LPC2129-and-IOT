#include<lpc21xx.h>
#include "header.h"

void lcd_data(unsigned char data)
{
//higher nibble
IOCLR1 = 0XFE<<16;
IOSET1 = (data & 0XF0) << 16; // 'A' = data;
IOSET1 = 1<<17;
IOCLR1 = 1<<18;
IOSET1 = 1<<19;
delay_ms(2);
IOCLR1 = 1<<19;

//lower nibble
IOCLR1 = 0XFE<<16;
IOSET1 = (data & 0X0f) << 20;
IOSET1 = 1<<17;
IOCLR1 = 1<<18;
IOSET1 = 1<<19;
delay_ms(2);
IOCLR1 = 1<<19;
}

void lcd_cmd(unsigned char cmd)
{
//higher nibble
IOCLR1 = 0XFE<<16;
IOSET1 = (cmd & 0XF0) << 16; // 0x01 = cmd
IOCLR1 = 1<<17;
IOCLR1 = 1<<18;
IOSET1 = 1<<19;
delay_ms(2);
IOCLR1 = 1<<19;

//lower nibble
IOCLR1 = 0XFE<<16;
IOSET1 = (cmd & 0X0F) << 20;
IOCLR1 = 1<<17;
IOCLR1 = 1<<18;
IOSET1 = 1<<19;
delay_ms(2);
IOCLR1 = 1<<19;
}
void lcd_init(void)
{
IODIR1 = 0XFE<<16;
PINSEL2 = 0X0;
lcd_cmd(0x02);// lcd 4 bit mode
lcd_cmd(0x28);// 4 bit 2 line
lcd_cmd(0x0e);// dislpay on, cursor on // display on, cursor off(0x0c)
lcd_cmd(0x01);// clear lcd display
}

void lcd_str(char *p)
{
while(*p!=0)
{
lcd_data(*p);
p++;
}
}

void lcd_float(float num)
{
int i,j;
int i_int;
int f_fra;
char a[20];
if(num < 0)
{
lcd_data('-');
num = -num;
}
if(num==0)
{
lcd_data('0');
}
i_int = (int)num;
f_fra = (num - i_int)*1000; 
i=0;
while(i_int>0)
{
a[i] = i_int%10+48;
	i_int = i_int/10;
	i++;
}
for(j = i-1;j>=0;j--)
{
lcd_data(a[j]);
}
lcd_data('.'); // after .
i = 0;
while(f_fra > 0)
{
a[i] = f_fra%10+48;
	f_fra = f_fra/10;
	i++;
}
for(j = i-1; j>= 0; j--)
{
lcd_data(a[j]);
}
}

