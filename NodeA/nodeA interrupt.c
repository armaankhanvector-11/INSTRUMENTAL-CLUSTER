
 #include<lpc21xx.h> #include "header.h"
u32 HEAD_LIGHT,INDICATOR,CENTRAL_LOCK;
#define LED1 (1<<4)
#define LED2 (1<<5) #define LED3 (1<<6) void ext_int0_handler(void)__irq
{
        IODIR0|=LED2|LED3|LED1;
        IOSET0=LED2|LED3|LED1;
        HEAD_LIGHT^=1;
        if(HEAD_LIGHT)
        IOCLR0=LED1;
        else
        IOSET0=LED1;
        EXTINT=1<<0;
        VICVectAddr=0;
}
void ext_int1_handler(void)__irq
{
        IODIR0|=LED2|LED3|LED1;
        IOSET0=LED2|LED3|LED1;
        INDICATOR^=1;
        if(INDICATOR)
        {
        IOCLR0=LED2;
        //delay_ms(500);
        //IOSET0=LED2;
//delay_ms(100);
// IOCLR0=LED2;
// delay_ms(500);
        }
        else
        IOSET0=LED2;
        EXTINT=1<<1;
        VICVectAddr=0;
}
void ext_int2_handler(void)__irq
{
        IODIR0|=LED2|LED3|LED1;
        IOSET0=LED2|LED3|LED1;
        CENTRAL_LOCK^=1;
        if(CENTRAL_LOCK)
        IOCLR0=LED3;
        else
        IOSET0=LED3;
        EXTINT=1<<2;
        VICVectAddr=0;
}
void config_vic_for_ext_int2(void)
{
        PINSEL1|=1; // 0 p0.16
        PINSEL0|=0xA0000000; //1 & 2 p0.14 and 15
        EXTMODE=7;//EDGE TRIGGER
        EXTPOLAR=0;//EINT1 IS ACTIVE low
        VICIntEnable=(7<<14);
        VICIntSelect=0;//IRQ INTERERUPT
        VICVectCntl0=14|(1<<5);//PIN 16
        VICVectAddr0=(u32)ext_int0_handler;//EINT0
        VICVectCntl1=15|(1<<5);//PIN 14
        VICVectAddr1=(u32)ext_int1_handler;//EINT0
        VICVectCntl2=16|(1<<5);//PIN 15
        VICVectAddr2=(u32)ext_int2_handler;//
}
