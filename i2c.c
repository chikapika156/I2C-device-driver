#include "i2c.h"

void I2C_Start(){
SSCON |=0x20; //set STA 
SSCON &= ~(0x08);
while(!(SSCON & 0x08)); //wait till SI set
SSCON &= ~(0x20); // clear STA
}
	
void I2C_Stop(){
SSCON |=0x10; //set STO 
SSCON &= ~(0x08);
}
void I2C_Write(char c){
SSDAT=c;
SSCON &= ~(0x08);
while(!(SSCON & 0x08)); 
}
unsigned char I2C_Read(){
SSCON &= ~(0x08);
while(!(SSCON & 0x08)); 
return SSDAT;
}
void I2C_Ack(){

SSCON |= (0x04);// ack 

}
void I2C_Nack(){
SSCON &= ~(0x04);// nack 

}


