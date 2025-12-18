#include<LPC21xx.h>
#include "types.h"
#include "adc.h"
#include "delay.h"
#include "lcd.h"
#include "gpio.h"
#include "can.h"
#include "convert.h"
#include "interrupt.h"

#define sym_left  1
#define sym_right 2
#define sym_fuel  3 
#define sym_engT  4

#define deshboard_side_id 		5
#define fuel_side_id 			10
#define eng_temp_side_id 		20

int fuel_level;
int eng_temp;
char left_sign;
char right_sign;

CAN_frame tx_frame;
CAN_frame rx_frame;

char can_data_receive=0;
char can_data_transmit=0;

void start_code(void);
void update_data(void);
void fuel_level_measurement(void);
void print_data_on_lcd(void);
void engine_temp_measuremnt(void);

int main(){

	p0_portMode(0,0xFF);
	p0_ByteWrite(0,0xFF);
	p0_pinSelect(27,0x01);
	p0_pinSelect(28,0x01);
	
	init_interrupt(14,14,EXT0_ISR);
	p0_pinSelect(16,0x01);
	EXTMODE|=1<<0;
	EXTPOLAR|=0<<0;	
	
	init_interrupt(17,15,EXT3_ISR);
	p0_pinSelect(20,0x03);
	EXTMODE|=1<<3;
	EXTPOLAR|=0<<3;										
//	init_adc(1);
	init_lcd(1,21,22);
	
	init_can(1,125000,24);
	
	tx_frame.ID=deshboard_side_id;
//	tx_frame.ID=eng_temp_side_id;
	tx_frame.DLC=8;
	tx_frame.RTR=0;
	start_code();
	
	while(1){
		
		//fuel_level_measurement();
		//engine_temp_measuremnt();
		can_tx();
		can_rx();
		can_rx_data();
		print_data_on_lcd();
	}
}


void EXT0_ISR(void) __irq
{
	int temp=EXTINT;
 	if(left_sign==1)
	{
		left_sign=0;
	}
	else
	{
		right_sign=0;
		left_sign=1;
	}
	EXTINT=temp;
	tx_frame.DATA1=sym_left;
	tx_frame.DATA2=left_sign;
	can_data_transmit=1;
	can_tx();
	VICVectAddr=0;
}


void EXT3_ISR(void) __irq
{
int temp=EXTINT;
 	if(right_sign==1)
	{
		right_sign=0;
	}
	else
	{
		right_sign=1;
		left_sign=0;
	}
	EXTINT=temp;
	tx_frame.DATA1=sym_right;
	tx_frame.DATA2=right_sign;
	can_data_transmit=1;
	can_tx();
	VICVectAddr=0;
}


