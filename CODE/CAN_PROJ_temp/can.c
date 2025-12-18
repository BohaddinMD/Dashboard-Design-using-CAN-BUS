#include <LPC21XX.h>
#include "can.h"
#include "gpio.h"
#include "macro.h"

#define pclk 15000000
#define SAM 0

#define sym_left  1
#define sym_right 2
#define sym_fuel  3 
#define sym_engT  4

char tx_done=0;

extern int fuel_level;
extern int eng_temp;
extern char left_sign;
extern char right_sign;

extern char can_data_receive;
extern char can_data_transmit;

extern CAN_frame tx_frame;
extern CAN_frame rx_frame;

void init_can(char can_no,int clock_rate,char quanta)
{
	
	int BRP=(pclk/(clock_rate*quanta))-1;
	int TSEG1 = (int)((0.7*quanta)-1);
	int TSEG2 = (quanta-(1+TSEG1));
	char SJW=((TSEG2>=4)?4:(TSEG2));
	int BTR_LVAL= (SAM<<23 |  (TSEG2-1)<<20 | (TSEG1-1)<<16 | (SJW-1)<<14 | BRP);
	
	if(can_no==1)
		p0_pinSelect(25,1);
	else
	{
		p0_pinSelect(23,1);	
		p0_pinSelect(24,1);
	}
	
	if(can_no==1)
	{
	C1MOD=1;
	AFMR=2;
	C1BTR=BTR_LVAL;
	C1MOD=0;
	}
	else
	{
	C2MOD=1;
	AFMR=2;
	C2BTR=BTR_LVAL;
	C2MOD=0;
	}
	
}

void can_tx()
{
	if(can_data_transmit && tx_done && RDBIT(C1GSR,2))
	{	
	//	p0_BitWrite(0,0);
		tx_done=0;
		C1TID1=tx_frame.ID;
		C1TFI1= tx_frame.RTR<<30 | tx_frame.DLC<<16;
		if(tx_frame.RTR==0)
		{
		C1TDA1=tx_frame.DATA1;
		C1TDB1=tx_frame.DATA2;
		}
		C1CMR = (1<<5)|(1<<0);
		
	}
	if(RDBIT(C1GSR,3))
	{
			can_data_transmit=0;
			tx_done=1;
		//	p0_BitWrite(0,1);
	}

	
}

void can_rx()
{
	if(RDBIT(C1GSR,0)==1)
	{
	//	p0_BitWrite(1,0);
		rx_frame.ID=C1RID;
		rx_frame.RTR=(C1RFS>>30)&1;
		rx_frame.DLC=(C1RFS>>16)&15;
		if(rx_frame.RTR==0)
		{
			rx_frame.DATA1=C1RDA;
			rx_frame.DATA2=C1RDB;
		}
		SETBIT(C1CMR,2);
		can_data_receive=1;
	//	p0_BitWrite(1,1);
	}
}


void can_rx_data()
{
	if(can_data_receive)
	{
		 switch(rx_frame.DATA1)
		 {
			 case sym_left:	
					if(rx_frame.DATA2==0)
							left_sign=0;
					else
							left_sign=1;
							right_sign=0;
					break;
			 
			 case sym_right:
				 if(rx_frame.DATA2==0)
							right_sign=0;
					else
							right_sign=1;
							left_sign=0;
					break;
			
		/*	 case sym_fuel:
					rx_frame.DATA2=fuel_level;
					break;
			 
			 case sym_engT:
					rx_frame.DATA2=eng_temp;
					break;
	*/	 }
			 
	}
	can_data_receive=0;
}











