/*!
** Copyright 2020 NXP
** @file main.c
** @brief
**         Main module.
**         This module contains user's application code.
*/
/*!
**  @addtogroup main_module main module documentation
**  @{
*/
/* MODULE main */


/* Including necessary configuration files. */
#include "sdk_project_config.h"
#include "interrupt_manager.h"

volatile int exit_code = 0;
/* User includes */
#include <stdint.h>
#include "board.h"
#include "publicFunc.h"

const unsigned char  upper_line[] = "KL25Z 16x2 LCD";
const unsigned char  lower_line[] = "Using KSDK 1.3";

const unsigned char  initLCD[8]={0x02, 0x28, 0x0C,0x06,0x01,0x00};
volatile long 		 count;

uint16_t timeCnt=0;
uint16_t sysTick_1ms=0;
uint16_t cnt=0;

/* LPIT channel used */
#define LPIT_CHANNEL        0UL
#define LPIT_Channel_IRQn   LPIT0_Ch0_IRQn
/*!
  \brief The main function for the project.
  \details The startup initialization sequence is the following:
 * - startup asm routine
 * - main()
*/

/*!
 * @brief: LPIT interrupt handler.
 *         When an interrupt occurs clear channel flag and toggle LED0
 */
void LPIT_ISR(void)
{
	if (LPIT_DRV_GetInterruptFlagTimerChannels(INST_LPIT_CONFIG_1,(1 << LPIT_CHANNEL)))
	{
		/* Clear LPIT channel flag */
		LPIT_DRV_ClearInterruptFlagTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL));

		sysTick_1ms++;
	}
}

/*!
  \brief The main function for the project.
  \details The startup initialization sequence is the following:
 * - startup asm routine
 * - main()
*/
uint16_t add(uint8_t a, uint8_t b) {
    return a + b;
}
uint16_t mul(uint8_t a, uint8_t b) {
    return a * b;
}
uint16_t arithm_op (uint16_t (*callback_func)(uint8_t, uint8_t),uint8_t a, uint8_t b) {
    return callback_func(a,b);
}

void LPIT_Init(void)
{
    status_t status;
	/* Initialize LPIT instance 0
	 *  -   Reset and enable peripheral
	 */
	LPIT_DRV_Init(INST_LPIT_CONFIG_1, &lpit1_InitConfig);
	/* Initialize LPIT channel 0 and configure it as a periodic counter
	 * which is used to generate an interrupt every second.
	 */
	status = LPIT_DRV_InitChannel(INST_LPIT_CONFIG_1, LPIT_CHANNEL, &lpit1_ChnConfig0);
	DEV_ASSERT(status == STATUS_SUCCESS);

	/* Install LPIT_ISR as LPIT interrupt handler */
	INT_SYS_InstallHandler(LPIT_Channel_IRQn, &LPIT_ISR, NULL);

	/* Start LPIT0 channel 0 counter */
	LPIT_DRV_StartTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL));

	/* Peripherals Initialization is complete, now the program will wait for
	 * LPIT interrupt.
	 */
}

int main(void)
{
    /* Write your code here */
	  status_t error;
	  uint16_t timeCnt=0;

	  /* Configure clocks for PORT */
	  error = CLOCK_DRV_Init(&clockMan1_InitConfig0);
	  DEV_ASSERT(error == STATUS_SUCCESS);
	  /* Set pins as GPIO */
	  error = PINS_DRV_Init(NUM_OF_CONFIGURED_PINS0, g_pin_mux_InitConfigArr0);
	  DEV_ASSERT(error == STATUS_SUCCESS);

	  /* Set Output value LED0 & LED1 */
	  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
	  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
	  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);


	  lcd_init();
	  LPIT_Init();

    for(;;)
    {
    	OSIF_TimeDelay(1);


    	//PINS_DRV_TogglePins(LED_GPIO_PORT, 1 << LED1);

    	if(sysTick_1ms>=500)
    	{
    		sysTick_1ms=0;

			switch(timeCnt)
			{
				case 0:
					  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
					  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
					  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
					timeCnt++;
					break;
				case 2:
					  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
					  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
					  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
					timeCnt++;
					break;
				case 4:
					  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
					  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
					  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
					timeCnt++;
					break;
				case 6:
					  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
					  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
					  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
					timeCnt++;
					break;
				case 8:
					  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
					  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
					  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
					timeCnt++;
					break;
				case 10:
					  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
					  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
					  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
					timeCnt++;
					break;
				case 12:
					  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
					  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
					  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
					timeCnt++;
					break;
				case 14:
					  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
					  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
					  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
					timeCnt++;
					break;
				default:
					PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
					PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
					PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
					timeCnt++;
					if(timeCnt>=14)
						timeCnt=0;
			}
    	}
    }
    return exit_code;
}

/* END main */
/*!
** @}
*/
