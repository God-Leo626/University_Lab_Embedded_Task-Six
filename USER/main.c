#include "delay.h"
#include "sys.h"
#include "usart.h"
#include "usmart.h"	 
#include "24cxx.h"	 
#include "myiic.h"

/************************************************
 ALIENTEK战舰STM32开发板实验23
 IIC 实验 
 技术支持：www.openedv.com
 淘宝店铺：http://eboard.taobao.com 
 关注微信公众平台微信号："正点原子"，免费获取STM32资料。
 广州市星翼电子科技有限公司  
 作者：正点原子 @ALIENTEK
************************************************/				 	
//要写入到24c02的字符串数组

u8 sign;
int main()
{
	u8 t,len;
	u8 data[USART_REC_LEN];
	uart_init(115200);
	delay_init();	    	 
  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	AT24CXX_Init();
	AT24CXX_Read(0,data,USART_REC_LEN);
	printf("\r\n\r\n%s\r\n\r\n",data);
	while(1)
	{
		if(USART_RX_STA&0x8000)
  { len=USART_RX_STA&0x3f; 
    printf("\r\n您发送的消息:\r\n\r\n\r\n");
    for(t=0;t<len;t++)
   { USART_SendData(USART1, USART_RX_BUF[t]); 
     while(USART_GetFlagStatus(USART1,USART_FLAG_TC)!=SET);
	 }
	   delay_ms(200);
	   delay_ms(100);
	   printf("\r\n\r\n数据已保存!\r\n\r\n");
	   USART_RX_STA=0;
	 }
		if(sign==1)
		{
		AT24CXX_Write(0,USART_RX_BUF,USART_REC_LEN);
		}
	}
}

