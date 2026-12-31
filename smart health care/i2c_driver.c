#include <LPC21xx.H> 
#include"header.h" 
int id1;
void i2c_init(void)
{
 PINSEL0|=0x50;
I2CONSET=(1<<6);
 I2SCLH=I2SCLL=75;
 }
#define SI ((I2CONSET>>3)&1) 
void i2c_send(u8 sa,u8 mr,u8 data)
{  
I2CONSET=(1<<5);
 I2CONCLR=(1<<3);
 while(SI==0);
 I2CONCLR=(1<<5);
 I2DAT=sa;
 I2CONCLR=(1<<3);
while(SI==0);
 if(I2STAT==0x20)
{
 uart0_tx_string("SendErr: SA+W\r\n");
 goto exit; 
} 
I2DAT=mr;
 I2CONCLR=(1<<3); 
while(SI==0);
 if(I2STAT==0x30)
{
 uart0_tx_string("sendErr: Mr Addr\r\n"); 
goto exit;
 }
I2DAT=data;
 I2CONCLR=(1<<3);
 while(SI==0); 
if(I2STAT==0x30)
{ 
uart0_tx_string("sendErr: Data\r\n"); 
}
exit:
 I2CONSET=(1<<4);
I2CONCLR=(1<<3);
 }
u8 i2c_receive(u8 sa, u8 mr)
{
 u8 temp;
 I2CONSET=(1<<5); 
I2CONCLR=(1<<3); 
while(SI==0);
I2CONCLR=(1<<5); 
I2DAT=sa&0xFE;
 I2CONCLR=(1<<3);
 while(SI==0); 
uart0_tx_string("Status received"); 
if(I2STAT==0x20)
{
 uart0_tx_string("rec Err: SA+W\r\n"); 
goto exit; 
} 
I2DAT=mr;
 I2CONCLR=(1<<3);
 while(SI==0);
 if(I2STAT==0x30)
{ 
uart0_tx_string("rec Err: Mr Addr\r\n"); 
goto exit;
 }
I2CONSET=(1<<5);
 I2CONCLR=(1<<3);
 while(SI==0); 
I2CONCLR=(1<<5);
 I2DAT=sa;
I2CONCLR=(1<<3);
 while(SI==0); 
if(I2STAT==0x48)
{
 uart0_tx_string("rec Err: SA+R\r\n");
 goto exit;
 }
 I2CONCLR=(1<<3);
 while(SI==0);
temp=I2DAT;
 exit:
 I2CONSET=(1<<4);
 I2CONCLR=(1<<3);
return temp;
 }

void i2c_read_buf(u8 sa,u8 mr,u8 *buf,u8 len)
 { 
u8 i;
 I2CONSET=(1<<5);
 I2CONCLR=(1<<3);
 while(SI==0); 
I2CONCLR=(1<<5);
I2DAT=(sa&0XFE);
 I2CONCLR=(1<<3);
 while(SI==0); 
if(I2STAT==0x20)
 {
 uart0_tx_string("mult Err: SA+W\r\n");
 goto exit;
 }
  I2DAT=mr;
 I2CONCLR=(1<<3);
 while(SI==0);
 if(I2STAT==0x30)
{ 
uart0_tx_string("mult Err: Mr Addr\r\n");
 goto exit;
 }
 I2CONSET=(1<<5); 
I2CONCLR=(1<<3);
 while(SI==0);
 I2CONCLR=(1<<5);
  I2DAT=sa;
 I2CONCLR=(1<<3); 
while(SI==0);
 if(I2STAT==0x48)
{ 
uart0_tx_string("mult Err: SA+R\r\n");
 goto exit;
 }
  for(i=0;i<len;i++)
 {
 if(i==(len-1))
 {
 I2CONCLR=(1<<2); 
}
 else
 {
 I2CONSET=(1<<2);
 }
 I2CONCLR=(1<<3);
 while(SI==0); 
buf[i]=I2DAT;
}
 exit:
 I2CONSET=(1<<4);
 I2CONCLR=(1<<3);
 }

