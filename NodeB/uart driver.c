 #include<lpc21xx.h> #include "header.h" void uart0_init(unsigned int baud)
{
        int result=0,pclk;
        if(VPBDIV==0X00)
                pclk=15000000;
        else if(VPBDIV==0X01)                 pclk=60000000;
        else if(VPBDIV==0X02)                 pclk=30000000;
        result=pclk/(16*baud);         PINSEL0|=0X5;
        U0LCR=0X83;
        U0DLL=result&0xff;
        U0DLM=(result>>8)&0xff;
        U0LCR=0X03;
}
//PRINTING DATA #define THRE ((U0LSR>>5)&1) void uart0_tx(unsigned char data)
{
        while(THRE==0);
        U0THR=data; }
//SCANNING CHAR #define RDR (U0LSR&1) unsigned char uart0_rx() {
        while(RDR==0);
        return U0RBR;
}
//UART STRING void uart0_tx_string(s8 *p) {
        while(*p!=0)
        {
                uart0_tx(*p);
                p++;
        }
} void uart0_int(s32 num)
{
        int a[10],i;
        if(num==0)
                uart0_tx('0');
        if(num<0)
        {
                uart0_tx('-');
                num=-num;
        }
        i=0;
        while(num>0)
        {
                a[i]=num%10+48;
                num=num/10;
                i++;
        }
        for(i=i-1;i>=0;i--)
        {
                uart0_tx(a[i]);
        }
} void uart0_float(float f) {
        int num;
        if(f==0)
        {
                uart0_tx_string("0.0");
                return;
        }
        if(f<0)
        {
                uart0_tx('-');
                f=-f;
        }
        num=f;
        uart0_int(num);
        uart0_tx('.');
        num=(f-num)*1000;
        uart0_int(num);
}

