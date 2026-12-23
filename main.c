#include <lpc21xx.h> 
#include "header.h" 
 
volatile int Tintr = 0,Gintr=0,Fintr=0,Vintr=0;  
 
int main() { 
    float temp; 
    unsigned int mq2; 
 
    adc_init();       
    uart0_init(9600); 
 init_timer1_intr(); 
 
     
    IODIR0 &= ~(1 << 8);                     
    IODIR0 |= (FLED | TLED | VLED | GLED);  
    IOSET0 = (FLED | TLED | VLED | GLED);      
 
     
 
    uart0_tx_string("ARM PROJECT\r\n"); 
 
    while (1) { 
        if (Tintr == 1)  
  { 
   temp = temp_sensor(); 
            if (temp > 40)  
   { 
                IOCLR0 = TLED; 
                uart0_tx_string("Temperature(high): "); 
                uart0_float(temp); 
                uart0_tx_string("\r\n"); 
            }  
   else 
    { 
                IOSET0 = TLED; 
                uart0_tx_string("Temperature(low): "); 
                uart0_float(temp); 
                uart0_tx_string("\r\n"); 
            } 
   Tintr=0; 
   } 
   if(Vintr==1) 
   { 
            if (VIB == 1) 
    { 
                IOCLR0 = VLED; 
                uart0_tx_string("Vibration detected\r\n"); 
            } 
    else 
     { 
                IOSET0 = VLED; 
                uart0_tx_string("Vibration not detected\r\n"); 
            } 
    Vintr=0; 
    } 
             
    
   if(Gintr==1) 
   { 
            mq2 = mq2_fun(); 
            if (mq2 >= 100)  
   { 
                IOCLR0 = GLED; 
                uart0_tx_string("Harmful gas is detected\r\n"); 
    uart0_integer(mq2); 
                uart0_tx_string("\r\n"); 
            }  
   else 
    { 
                IOSET0 = GLED; 
                uart0_tx_string("Gas Sensor: "); 
                uart0_integer(mq2); 
                uart0_tx_string("\r\n"); 
            } 
   Gintr=0; 
   } 
   if(Fintr==1) 
   { 
            if (FLAME == 0) 
    { 
                IOCLR0 = FLED; // LED ON 
                uart0_tx_string("Flame Detected\r\n"); 
            }  
   else 
    { 
                IOSET0 = FLED; // LED OFF 
                uart0_tx_string("Flame Not Detected\r\n"); 
            } 
   
   uart0_tx_string("\r"); 
   Fintr=0; 
   } 
        } 
    
} 
