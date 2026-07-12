#include <at89c5131.h>
#include "lcd.h"
#include "i2c.c"
unsigned char readbyte(unsigned char adr);
long signed int bmp280_compensate_T_int32(long signed int adc_T);
void lcd_display_hex(unsigned char val);
const unsigned char address= 0x76<<1; 
unsigned short dig_T1=0;
short dig_T2=0;
short dig_T3=0;
void main()
{ /*
	INITIALIZATIONS
	initialize the LCD
	initialize the SSCON register		*/
	//dig_T1, adc_T

	unsigned char id_reg= 0xD0;
	unsigned char id= 0;
	unsigned char xlsb_a= 0xFC;
	unsigned char lsb_a= 0xFB;
	unsigned char msb_a= 0xFA;
	unsigned char ctrl_meas_a= 0xF4;
	unsigned char xlsb=0;
	unsigned char lsb=0;
	unsigned char msb=0;
	unsigned char lsb_T1_a= 0x88;
	unsigned char msb_T1_a= 0x89;
	unsigned char lsb_T2_a= 0x8A;
	unsigned char msb_T2_a= 0x8B;
	unsigned char lsb_T3_a= 0x8C;
	unsigned char msb_T3_a= 0x8D;
	long signed int adc_t=0;
	long unsigned int final=0;
	
	lcd_init();
	msdelay(4);
	lcd_cmd(0x80);
	SSADR = 0x00;
	SSCON= 0x40; //uses the default bit rate of --- and enables sync serial interface
	SSDAT=0x00;
	//change the control reg bits so that it is in normal mode and osrs_t is 001
	I2C_Start();

	I2C_Write(address);

	I2C_Write(ctrl_meas_a);
	I2C_Write(0x21);
	msdelay(50);

	dig_T1|=readbyte(lsb_T1_a);
	dig_T1|=readbyte(msb_T1_a)<<8;
	dig_T2|=readbyte(lsb_T2_a);
	dig_T2|=readbyte(msb_T2_a)<<8;
	dig_T3|=readbyte(lsb_T3_a);
	dig_T3|=readbyte(msb_T3_a)<<8;
	

	xlsb=readbyte(xlsb_a);
	lsb=readbyte(lsb_a);
	msb=readbyte(msb_a);
	I2C_Start();
	I2C_Write(address);
	I2C_Write(id_reg);
	I2C_Start();
	I2C_Write(address|0x01);
	I2C_Nack();
	id=I2C_Read();

	adc_t|=(((long signed int)msb<<12)|((long signed int)lsb<<4)|((long signed int)xlsb>>4));
	final=(long unsigned int)bmp280_compensate_T_int32(adc_t);
	lcd_write_char((final/10000)%10+'0');
	lcd_write_char((final/1000)%10+'0');
	lcd_write_char((final/100)%10+'0');
	lcd_write_char('.');
	lcd_write_char((final/10)%10+'0');
	lcd_write_char((final)%10+'0');
	
	I2C_Stop();
	while(1);
}

void lcd_display_hex(unsigned char val)
{
    unsigned char high, low;

    high = (val >> 4) & 0x0F;
    low  = val & 0x0F;

    lcd_write_char(high + (high < 10 ? '0' : 'A' - 10));
    lcd_write_char(low  + (low  < 10 ? '0' : 'A' - 10));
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

unsigned char readbyte(unsigned char adr)
{
    I2C_Start();
		I2C_Write(address);
		I2C_Write(adr);
		I2C_Start();
		I2C_Write(address|0x01);
		return I2C_Read();

    
}

