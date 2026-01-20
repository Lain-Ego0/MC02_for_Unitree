#ifndef __USRAT_H
#define __USRAT_H 

#include "stm32h7xx_hal.h"
#include "usart.h"

#define Remote_type 0   //0为天地飞 1为大疆

#define DBUS_MAX_LEN   50
#define DBUS_BUFLEN   18
#define SBUS_BUFLEN   25

#define __packed __attribute__((packed))

#define receive_size 33 //ops接收
#define g 9.8
#define INT16_MAX_SCALE 32768.0f

// 数据帧的定义
#define FRAME_HEADER  0xFE
#define FRAME_TAIL    0xFF
#define DATA_LENGTH   8


typedef struct
{
	char sum[3];
	float accx;
	float accy;
	float accz;
	float angular_vex;
	float angular_vey;
	float angular_vez;

	float yaw;
	float roll;
	float pitch;
	int T;
}imu_measure_t;



typedef struct
{
  int16_t ch0;
  int16_t ch1;
  int16_t ch2;
  int16_t ch3;
  int16_t roll;
  uint8_t sw1;
  uint8_t sw2;
} __packed __attribute__((packed)) rc_info_t ;
 
#define rc_Init   \
{                 \
		0,            \
		0,            \
		0,            \
		0,            \
		0,            \
		0,            \
		0,            \
} 


typedef struct
{
	/* 遥感数据 */
	int Y;
	int X;
	int Z;
	int yaw;//油门
	/* 拨码开关 */
	int SA;  //底盘运动模式
	int SB;	 //爪子模式
	int SC;	 //俯仰角调节模式
	int SD;		//这是一个上拨开关 用来做舵机的翻转
	
	int rotary;	//旋钮
	int idler;	//滚轮
	
	/*检测是否连接成功*/
	uint8_t open;
}subs_measure_t;

void dbus_uart_receive_handler(UART_HandleTypeDef *huart);
void dbus_uart_init(void);
void remote_deal(void);
//const imu_measure_t *get_imu_measure_point(void);
const rc_info_t *get_dubs_measure_point(void);
const subs_measure_t *get_subs_measure_point(void);
#endif

