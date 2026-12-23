#include<lpc21xx.h> 
#include "header.h" 
float temp_sensor(void) 
{ 
unsigned int adc_value; 
int i; 
float vout,temp,sum=0.0,avg; 
for(i=0;i<30;i++) 
{ 
adc_value=adc_read(1); 
vout=(adc_value*3.3)/1023.0; 
temp=vout*100.0; 
sum+=temp; 
} 
avg=sum/30.0; 
return avg ; 
} 
