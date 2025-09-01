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

volatile int exit_code = 0;
/* User includes */
#include <stdint.h>

#define EVB

#ifdef EVB
	#define PCC_CLOCK	PCC_PORTD_CLOCK
	#define LED_PORT 	PTD
	#define Red_LED  	15
	#define Blue_LED  	0
	#define Green_LED  	16
#else
	#define PCC_CLOCK	PCC_PORTC_CLOCK
	#define LED0_PORT PTC
	#define LED0_PIN  0
	#define LED1_PORT PTC
	#define LED1_PIN  1
#endif
/*!
  \brief The main function for the project.
  \details The startup initialization sequence is the following:
 * - startup asm routine
 * - main()
*/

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


    for(;;)
    {
    	OSIF_TimeDelay(500);
    	switch(timeCnt)
    	{
    		case 0:
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
        		timeCnt++;
        		break;
    		case 1:
    			  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
        		timeCnt++;
        		break;
    		case 2:
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
    			  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
        		timeCnt++;
        		break;
    		case 3:
    			  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
    			  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
        		timeCnt++;
        		break;
    		case 4:
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
    			  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
        		timeCnt++;
        		break;
    		case 5:
    			  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
    			  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
        		timeCnt++;
        		break;
    		case 6:
    			  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
    			  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
    			  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
        		timeCnt++;
        		break;
    		case 7:
    			  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
    			  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
    			  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
        		timeCnt=0;
        		break;
    		default:
    			timeCnt=0;
    	}
    }
    return exit_code;
}

/* END main */
/*!
** @}
*/
