typedef struct 
{
	unsigned int ID;
	unsigned int RTR:1;
	unsigned int DLC:4;
	int DATA1,DATA2;
	
}CAN_frame;	

void init_can(char can_no,int clock_rate,char quanta);
void can_tx(void);
void can_rx(void);
void can_rx_data(void);



