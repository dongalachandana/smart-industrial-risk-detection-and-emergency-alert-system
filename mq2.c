
#include<lpc21xx.h> 
#include"header.h" 
unsigned int mq2_fun() 
{ 
unsigned int adc_val; 
adc_init(); 
uart0_init(9600); 
adc_val=adc_read(3); 
return adc_val; 
} 
