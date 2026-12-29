 c_driver.c
#include<lpc21xx.h> void adc_init(){         PINSEL1=0X15400000;
        ADCR=0X00200400;// 2 PDN
}
unsigned int adc_read(unsigned int cm){
        unsigned int result=0;
        ADCR|=(1<<cm);
        ADCR|=1<<24;
        while(((ADDR>>31)&1)==0);
        ADCR^=(1<<24);
        ADCR^=(1<<cm);
        result=(ADDR
>>6)&0X3FF;
}
