#include "lcd.h"
#include "adc.h"
#include "delay.h"
#include "gpio.h"
#include "can.h"
#include "convert.h"

#define sym_fuel  3 
#define sym_engT  4

#define MIN_LEVEL 90
#define MAX_LEVEL 760

extern int fuel_level;
extern int eng_temp;
extern char left_sign;
extern char right_sign;

extern CAN_frame tx_frame;
extern char can_data_transmit;

char glow=0;
char cnt=0;
char fuel_cnt=0;
signed char j=0;
char reset=1;
void side_indicator(void);
void side_led(void);

void start_code()
{
/*	char fuel_symbol[]={0xff,0x0a,0x0a,0x0e,0x0e,0xff,0xff};
	char fuel_mark[]={0xff,0xff,0xff,0xff,0xff,0xff,0xff};
	char right[]={0x18,0x1c,0x1e,0x1f,0x1e,0x1c,0x18};
	char left[]={0x03,0x07,0x0f,0x1f,0x0f,0x07,0x03};
	char temp[]={0x04,0x0a,0x0a,0x0e,0x1f,0x1f,0x0e};
	char dot[]={0x18,0x18,0x00,0x07,0x08,0x08,0x07};
	
	custom_char_gen(fuel_symbol,0);
	custom_char_gen(fuel_mark,1);
	custom_char_gen(right,2);
	custom_char_gen(left,3);
	custom_char_gen(temp,4);
	custom_char_gen(dot,5);
	
	custom_char_at_pos(fuel_symbol,1,12);
	
*/	start_adc();
}

/*void print_data_on_lcd()
{
	int i;	
	
	clr_lcd();
	set_cursor(1,1);	
	dataWrite(4);
	lcd_string_at_pos(1,2,itoa(eng_temp,2));
	dataWrite(5);
	//lcd_char('C');
	side_indicator();
	side_led();
	lcd_string_at_pos(2,0,"E");
	for(i=0;i<((float)fuel_level/11)&&(i<=8) && (fuel_level>=3);i++)
	{
			set_cursor(2,i+1);	
			dataWrite(1);
	}
	lcd_string_at_pos(2,10,"F");
	set_cursor(2,12);
	dataWrite(0);
	lcd_string_at_pos(2,13,itoa(fuel_level,2)); 
	lcd_char('%');
	delay_ms(100);
}
*/

void fuel_level_measurement(void)
{
//	if(fuel_cnt==5)
//	{
		int i;
		for(i=1;i<=10;i++)
		{
			fuel_level+=read_adc(1);
			delay_ms(1);		
		}
		fuel_level/=10;
		fuel_level=(int)fual_conversion(fuel_level,MIN_LEVEL,MAX_LEVEL);
		if(fuel_level<0) fuel_level=0;
		if(fuel_level>99) fuel_level=99;
		fuel_cnt=0;
		tx_frame.DATA1=sym_fuel;
		tx_frame.DATA2=fuel_level;
		can_data_transmit=1;
	//	can_tx();
		delay_ms(300);
//	}
//	fuel_cnt++;
}

float fual_conversion(int x,float min,float max)
{
	float z=100*((x-min)/(max-min));
	return z;
}

/*void engine_temp_measuremnt()
{
//	if(fuel_cnt==7)
//	{
		int i;float temp;
		for(i=1;i<=10;i++)
		{
			eng_temp+=read_adc(1);	
			delay_ms(1);
		}
		eng_temp/=10;
		temp=adc_map(eng_temp,0,3.3);
		eng_temp=(int)(temp*100);
		fuel_cnt=0;
		tx_frame.DATA1=sym_engT;
		tx_frame.DATA2=eng_temp;
		can_data_transmit=1;
		
//	}
	//fuel_cnt++;
	delay_ms(500);
}

void side_indicator()
{
	if(left_sign==0 && right_sign==0)
	{
	set_cursor(1,7);
	dataWrite(3);
	set_cursor(1,9);
	dataWrite(2);
	}
	else if(left_sign==1)
	{
		if(glow)
		{
			set_cursor(1,7);
			dataWrite(3);
		}
		set_cursor(1,9);
		dataWrite(2);
		cnt++;
		if(cnt==5) 
		{	
		glow=!glow;
		cnt=0;
		}
	}
	
	else if(right_sign==1)
	{
		if(glow)
		{
			set_cursor(1,9);
			dataWrite(2);
		}
		set_cursor(1,7);
		dataWrite(3);
		cnt++;
		if(cnt==5) 
		{	
		glow=!glow;
		cnt=0;
		}
	}	
}

void side_led()
{
	if(left_sign==1 && right_sign==0 && reset==1) j=0;
	if(right_sign==1 && left_sign==0 && reset==1) j=7;

	if(right_sign==1 && left_sign==0 ) 
	{
		reset=0;
		if(j==-1)
		{
			j=7;
			p0_ByteWrite(0,0xFF);
		}
		p0_BitWrite(j,0);
		
		j--;
		
	}
	else if(left_sign==1 && right_sign==0 ) 
	{
		reset=0;
		if(j==8)
		{
			j=0;
			p0_ByteWrite(0,0xFF);
		}
		p0_BitWrite(j,0);
		j++;
		
	}
	else
	{
		p0_ByteWrite(0,0xFF);
		reset=1;
	}

}

*/









