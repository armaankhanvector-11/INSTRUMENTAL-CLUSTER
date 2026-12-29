 #include<lpc21xx.h> #include "header1.h" void can1_init()
{
        PINSEL1=0x40000;//P0.25 CAN1 RX
        VPBDIV=1;//PCLK=60MHZ
        C1MOD=1;//RESET
        AFMR=2;//TO ACCEPT ALL
        C1BTR=0x001C001D;//BAUD IS 125KBPS
        C1MOD=0;
}
#define RBS (C1GSR&1) void can1_rx(CAN1 *ptr)
{
        while(RBS==0);//WAITING FOR THE DATAFRAME
        ptr->id=C1RID;
        ptr->dlc=(C1RFS>>16)&0xf;//extract dlc
        ptr->rtr=(C1RFS>>30)&0x1;//EXTRACT RTR
        ptr->ff=(C1RFS>>31)&1;//EXTRACT FRAME FORMAT
        if(ptr->rtr==0)//dataframe
        {
                ptr->byteA=C1RDA;//LOWER DATA
                ptr->byteB=C1RDB;//HGHER DATA
        }
        C1CMR=
(1<<2);//RELASE RX BUF
}

