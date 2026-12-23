#include<lpc21xx.h> 
#include"header.h" 
extern unsigned count=0; 
extern volatile int Tintr,Gintr,Fintr,Vintr; 
void Timer1_Handler(void)__irq 
{ 
count++; 
if(count%1==0) 
Tintr=1; 
if(count%2==0) 
Gintr=1; 
if(count%3==0) 
Fintr=1; 
if(count%4==0) 
Vintr=1; 
T1IR=1; 
VICVectAddr=0; 
} 
void init_timer1_intr(void) 
{ 
T1PC=0; 
T1PR=14999999; 
T1MR0=1; 
T1MCR=3; 
VICIntSelect=0; 
VICVectCntl5=5|(1<<5); 
VICVectAddr5=(unsigned int)Timer1_Handler; 
VICIntEnable=(1<<5); 
T1TCR=1; 
} 
