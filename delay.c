#include "main.h"

/**
  * @brief  微秒级延时
  * @param  xus 延时时长，范围：0~233015
  * @retval 无
  */

  
void Delay_us(uint32_t xus)
{
	uint32_t ticks;
     uint32_t told, tnow, tcnt = 0;
     uint32_t reload = SysTick->LOAD; /* LOAD 的值 */
     ticks = xus * 72; /* 需要的节拍数 */
     
     told = SysTick->VAL; /* 刚进入时的计数器值 */
     while (1)
     {
         tnow = SysTick->VAL;
         if (tnow != told)
         {
            if (tnow < told)
             {
                 tcnt += told - tnow; 
                /* 这里注意一下 SYSTICK 是一个递减的计数器就可以了 */
             }
             else
             {
                tcnt += reload - tnow + told;
             }
             told = tnow;
             if (tcnt >= ticks)
             {
                break; /* 时间超过/等于要延迟的时间,则退出 */
             }
         }
     };		//关闭定时器
}

/**
  * @brief  毫秒级延时
  * @param  xms 延时时长，范围：0~4294967295
  * @retval 无
  */
void Delay_ms(uint32_t xms)
{
	while(xms--)
	{
		Delay_us(1000);
	}
}
 
/**
  * @brief  秒级延时
  * @param  xs 延时时长，范围：0~4294967295
  * @retval 无
  */
void Delay_s(uint32_t xs)
{
	while(xs--)
	{
		Delay_ms(1000);
	}
} 
