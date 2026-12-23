#include<lpc21xx.h> 
#include"header.h" 
void uart0_init(unsigned int baud) 
{ 
int pclk,result=0; 
if(VPBDIV==0) 
pclk=15000000; 
else if(VPBDIV==1) 
pclk=60000000; 
else if(VPBDIV==2) 
pclk=30000000; 
result=pclk/(16*baud); 
PINSEL0|=0x5; 
U0LCR=0x83; 
U0DLL=(result&0xFF); 
U0DLM=((result>>8)&0xFF); 
U0LCR=0x03; 
} 
#define THRE ((U0LSR>>5)&1) 
void uart0_tx(unsigned char data) 
{ 
U0THR=data; 
while(THRE==0); 
} 
#define RDR (U0LSR&1) 
unsigned char uart0_rx() 
{ 
while(RDR==0); 
return U0RBR; 
} 
void uart0_tx_string(unsigned char *ptr) 
{ 
while(*ptr!=0) 
{ 
uart0_tx(*ptr); 
ptr++; 
} 
} 
void uart0_integer(int  num) 
{ 
int a[10],i; 
if(num==0) 
uart0_tx('0'); 
if(num<0) 
{ 
num=-num; 
uart0_tx('-'); 
} 
i=0; 
while(num>0) 
{ 
a[i]=num%10+48; 
num=num/10; 
i++; 
} 
for(i=i-1;i>=0;i--) 
{ 
uart0_tx(a[i]); 
} 
} 
void uart0_float(float f) 
{ 
int n; 
if(f==0) 
{ 
uart0_tx_string("0.0"); 
return; 
} 
if(f<0) 
{ 
uart0_tx('-'); 
f = -f; 
} 
n = f; 
uart0_integer(n); 
uart0_tx('.'); 
n = (f - n) * 1000000; 
if(n<100000) 
uart0_tx('0'); 
if(n<10000) 
uart0_tx('0'); 
if(n<1000) 
uart0_tx('0'); 
if(n<100) 
uart0_tx('0'); 
if(n<10) 
uart0_tx('0'); 
uart0_integer(n); 
} 
