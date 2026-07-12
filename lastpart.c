#include <at89c5131.h>
#include "lcd.h"
#include "i2c.c"
#include "serial.h"
//use i2c to read the clock and then to read and calculate temperature at that timestamp
//then transmit the two via uart. 

//function declarations
unsigned char readbyte(unsigned char devadr,unsigned char adr);
long signed int bmp280_compensate_T_int32(long signed int adc_T);
long unsigned int getTemp();
void transmit_and_display_time();
//addresses and constants related to the temp sensor
const unsigned char address= 0x76<<1; 
const	unsigned char xlsb_a= 0xFC;
const	unsigned char lsb_a= 0xFB;
const	unsigned char msb_a= 0xFA;
const	unsigned char ctrl_meas_a= 0xF4;
const	unsigned char lsb_T1_a= 0x88;
const	unsigned char msb_T1_a= 0x89;
const	unsigned char lsb_T2_a= 0x8A;
const	unsigned char msb_T2_a= 0x8B;
const	unsigned char lsb_T3_a= 0x8C;
const	unsigned char msb_T3_a= 0x8D;
unsigned short dig_T1=0;
short dig_T2=0;
short dig_T3=0;
unsigned char id_reg= 0xD0;
unsigned char id= 0;
//addresses related to the rtc module
const unsigned char address_rtc= 0x68<<1; 
const	unsigned char sec_a= 0x00;
const	unsigned char min_a= 0x01;
const	unsigned char hr_a= 0x02;


//based on temp from before


void main(){
	long unsigned int temp=0;
	
	
 //initialize i2c 
	SSADR = 0x00;
	SSCON= 0x40; //uses the default bit rate of --- and enables sync serial interface
	SSDAT=0x00;
	uart_init();
	
	lcd_init();
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	
	
	I2C_Start();
	I2C_Write(address);
	I2C_Write(ctrl_meas_a);
	I2C_Write(0x23);
	I2C_Start();
	I2C_Write(address_rtc);
	I2C_Write(0x02);
	I2C_Write(0x00);
	I2C_Start();
	I2C_Write(address_rtc);
	I2C_Write(0x00);
	I2C_Write(0x00);
	I2C_Start();
	I2C_Write(address_rtc);
	I2C_Write(0x01);
	I2C_Write(0x00);

	dig_T1|=readbyte(address,lsb_T1_a);
	dig_T1|=readbyte(address,msb_T1_a)<<8;
	dig_T2|=readbyte(address,lsb_T2_a);
	dig_T2|=readbyte(address,msb_T2_a)<<8;
	dig_T3|=readbyte(address,lsb_T3_a);
	dig_T3|=readbyte(address,msb_T3_a)<<8;
	msdelay(300);

//	while(1){
	//timestamps approx every 2 s. 
	while(1){
	transmit_and_display_time();
	transmit_string(" ");
	temp=getTemp();
	transmit_char((temp/10000)%10+'0');
	transmit_char((temp/1000)%10+'0');
	transmit_char((temp/100)%10+'0');
	transmit_char('.');
	transmit_char((temp/10)%10+'0');
	transmit_char((temp)%10+'0');
	transmit_string(" \r\n");
	msdelay(500);
	msdelay(500);
	msdelay(500);
	msdelay(500);}
//	}

	
}
void transmit_and_display_time()
{ unsigned char sec=0;
	unsigned char min=0;
	unsigned char hr=0;
	
	
	lcd_init();
	msdelay(4);
	lcd_cmd(0x80);
	
	sec=readbyte(address_rtc,sec_a);
	min=readbyte(address_rtc,min_a);
	hr=readbyte(address_rtc,hr_a);
	lcd_write_char((hr>>4)+'0');
	lcd_write_char((hr&0x0F)+'0');
	lcd_write_char(':');
	lcd_write_char((min>>4)+'0');
	lcd_write_char((min&0x0F)+'0');
	lcd_write_char(':');
	lcd_write_char(((sec>>4)&0x07)+'0');
	lcd_write_char((sec&0x0F)+'0');
	
	transmit_char((hr>>4)+'0');
	transmit_char((hr&0x0F)+'0');
	transmit_char(':');
	transmit_char((min>>4)+'0');
	transmit_char((min&0x0F)+'0');
	transmit_char(':');
	transmit_char(((sec>>4)&0x07)+'0');
	transmit_char((sec&0x0F)+'0');
	
}
long unsigned int getTemp()
{ 
	unsigned char xlsb=0;
	unsigned char lsb=0;
	unsigned char msb=0;
	long signed int adc_t=0;
	long unsigned int final=0;
	xlsb=readbyte(address,xlsb_a);
	lsb=readbyte(address,lsb_a);
	msb=readbyte(address, msb_a);
	adc_t|=(((long signed int)msb<<12)|((long signed int)lsb<<4)|((long signed int)xlsb>>4));
	final=(long unsigned int)bmp280_compensate_T_int32(adc_t);
	return final;

}



long signed int t_fine;

long signed int bmp280_compensate_T_int32(long signed int adc_T)
{
    long signed int var1, var2, T;

    var1 = ((((adc_T >> 3) - ((long signed int)dig_T1 << 1)) * (long signed int)dig_T2) >> 11);

    var2 = (((((adc_T >> 4) - (long signed int)dig_T1) * ((adc_T >> 4) - (long signed int)dig_T1)) >> 12) * (long signed int)dig_T3) >> 14;

    t_fine = var1 + var2;

    T = (t_fine * 5 + 128) >> 8;

    return T;
}

unsigned char readbyte(unsigned char devadr,unsigned char adr)
{
    I2C_Start();
		I2C_Write(devadr);
		I2C_Write(adr);
		I2C_Start();
		I2C_Write(devadr|0x01);
		return I2C_Read();

    
}

