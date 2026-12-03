#ifndef ws2812_h__
#define ws2812_h__
#include "sys.h"                  // Device header

//端口修改处
#define WS_TIMES 1//和芯片主频有关，stm32f103用1，多试下，或者有条件的用示波器看下 
#define TH	PAout(0)=1;//PA0
#define TL	PAout(0)=0;//PA0

//RGB--定义了几个标准的rgb值 
#define WS_DARK 	0,0,0            //灭
#define WS_WHITE 	255,255,255		 //白色
#define WS_RED 		255,0,0          //红色
#define WS_GREEN 	0,255,0          //绿色
#define WS_BLUE 	0,0,255          //蓝色
#define WS_YELLO 	255,255,0        //黄色
#define WS_PURPLE   255,0,255        //紫色
#define WS_CYAN 	0,255,255        //青色

//extern u8 ws_data[];如果你需要在其他地方用到这个数组，就不注释 

void ws2812_init(void);//WS2812初始化
void ws2812_rgb(u8 ws_i,u8 ws_r,u8 ws_g,u8 ws_b);//灯位置，颜色
void ws2812_rgb_all(u8 ws_i,u8 ws_r,u8 ws_g,u8 ws_b);//几个灯，颜色
void ws2812_refresh(u8 ws_i);//刷新led数据（用几个灯就刷新几个）
void ws2812_reset(u8 ws_set);//ws2812_reset(0);//把所有值清零


void delay_250ns(void);
void send_0(void);
void send_1(void);
void send_res(void);

#endif 
