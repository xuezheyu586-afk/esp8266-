#include "stm32f10x.h"
#include "led.h"
#include "usart.h"
#include "delay.h"
#include "esp8266.h"
#include "ws2812.h"
/*****************辰哥单片机设计******************
											STM32
 * 项目			:	ESP8266模块通信实验                     
 * 版本			: V1.0
 * 日期			: 2024.9.30
 * MCU			:	STM32F103C8T6
 * 接口			:	参看usart2.h			
 * IP账号		:	辰哥单片机设计（同BILIBILI|抖音|快手|小红书|CSDN|公众号|视频号等）
 * 作者			:	辰哥 
 * 工作室		: 异方辰电子工作室
 * 讲解视频	:	https://www.bilibili.com/video/BV1oSxteYEZy/?share_source=copy_web
 * 官方网站	:	www.yfcdz.cn

**********************BEGIN***********************/

volatile uint8_t flag;

int main(void)
{ 
	
  SystemInit();//配置系统时钟为72M	
	delay_init(72);
	LED_Init();
	LED_On();
	USART_Config();
	ws2812_init();
	ESP8266_Init ();   //初始化WiFi模块使用的接口和外设（使用串口2）
  ESP8266_StaTcpClient ();//WiFi模块设置
	
	printf("Start \n");
	delay_ms(1000);
	

  while (1)
  {
		switch(flag)
		{
			case 'a': LED_On();break;//开灯
			
			case 'x': LED_Off();break;//关灯
			
			case 'w': ws2812_reset(0);    // 清空所有灯缓存
    
    for(uint8_t pos = 1; pos <= 8; pos++)
    {
        ws2812_rgb(pos, WS_WHITE);
    }
    ws2812_refresh(8);  // 刷新输出
								
													;break;//关灯
		case 'g': ws2812_reset(0);    // 清空所有灯缓存
    
    for(uint8_t pos = 1; pos <= 8; pos++)
    {
        ws2812_rgb(pos, WS_GREEN);
    }
    ws2812_refresh(8);  // 刷新输出
								
													;break;//关灯
			case 'b': ws2812_reset(0);    // 清空所有灯缓存
    
    for(uint8_t pos = 1; pos <= 8; pos++)
    {
        ws2812_rgb(pos, WS_BLUE);
    }
    ws2812_refresh(8);  // 刷新输出
								
													;break;//关灯
		case 'y': ws2812_reset(0);    // 清空所有灯缓存
    
    for(uint8_t pos = 1; pos <= 8; pos++)
    {
        ws2812_rgb(pos, WS_YELLO);
    }
    ws2812_refresh(8);  // 刷新输出
								
													;break;//关灯
		case 'p': ws2812_reset(0);    // 清空所有灯缓存
    
    for(uint8_t pos = 1; pos <= 8; pos++)
    {
        ws2812_rgb(pos, WS_PURPLE);
    }
    ws2812_refresh(8);  // 刷新输出
								
													;break;//关灯
		
		case 'c': ws2812_reset(0);    // 清空所有灯缓存
    
    for(uint8_t pos = 1; pos <= 8; pos++)
    {
        ws2812_rgb(pos, WS_CYAN );
    }
    ws2812_refresh(8);  // 刷新输出
								
													;break;//关灯
		
		case 'o': ws2812_reset(0);    // 清空所有灯缓存
    
    for(uint8_t pos = 1; pos <= 8; pos++)
    {
        ws2812_rgb(pos, WS_DARK );
    }
    ws2812_refresh(8);  // 刷新输出
								
													;break;//关灯
		
		}	
  }
}




