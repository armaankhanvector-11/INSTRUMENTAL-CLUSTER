 #include<lpc21xx.h>
#include "header.h" 
void can1_init()
{
        VPBDIV=1;//PCLK=60MHZ
        PINSEL1|=0x00040000;//po.25 rd1
        C1MOD=1;//SELETE RESET MODE
        C1BTR=0x0001C001D;//125kbps baud rate
        AFMR=2;
        C1MOD=0;//RESET
}
#define TCS ((C1GSR>>3)&1)//TO CHECK STATUS OF TRAMISSION void can1_tx(CAN1 v)
{
        C1TID1=v.id;//to store the identifier
        C1TFI1=v.dlc<<16;//to set dlc,rtr=0;ff=00(standard )rtr=0=dataframe
        if(v.rtr==0)
        {
                C1TDA1=v.byteA;//to send the data first lower 32bits
                C1TDB1=v.byteB;//to send the data last msb 32 bits
        }
        else
                C1TFI1|=(1<<30);//TO RTR VALUE WITH FLAG
        C1CMR=0x21;//select and txbuf1 & tramission
        while(TCS==0);
}

