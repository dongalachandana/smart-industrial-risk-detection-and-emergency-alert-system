extern void delay_sec(unsigned int sec); 
extern void delay_ms(unsigned int ms); 
extern void lcd_init(void); 
extern void lcd_cmd(unsigned int cmd); 
extern void lcd_data(unsigned int data); 
extern void lcd_cgram(void); 
extern void lcd_string(char *ptr); 
extern void lcd_integer(int num); 
extern void lcd_float(float num); 
extern void uart0_float(float f); 
extern void uart0_integer(int  num); 
extern void uart0_tx_string(unsigned char *ptr); 
extern void uart0_tx(unsigned char data); 
extern void uart0_init(unsigned int baud); 
extern void adc_init(void); 
extern unsigned int adc_read(unsigned int ch_num); 
extern void spi0_init(void); 
extern unsigned char spi0(unsigned char data); 
extern unsigned int mcp3204_adc_read(unsigned char ch_num); 
typedef unsigned int u32; 
typedef unsigned char u8; 
extern volatile int intr; 
extern float temp_sensor(void); 
extern unsigned int mq2_fun(void); 
extern void init_timer1_intr(void); 
#define FLAME ((IOPIN0>>8)&1) 
#define FLED (1<<9)  
#define VIB ((IOPIN0>>2)&1) 
#define TLED (1<<10) 
#define VLED (1<<11) 
#define GLED (1<<12) 
