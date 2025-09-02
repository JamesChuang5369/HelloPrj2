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
#define LPUART_INIT			lpuart_2_InitConfig0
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

/* Welcome message displayed at the console */
#define welcomeMsg "This example is an simple echo using LPUART\r\n\
it will send back any character you send to it.\r\n\
The board will greet you if you send 'Hello Board'\r\
\nNow you can begin typing:\r\n"

/* Error message displayed at the console, in case data is received erroneously */
#define errorMsg "An error occurred! The application will stop!\r\n"

/* Timeout in ms for blocking operations */
#define TIMEOUT     500U

/* Receive buffer size */
#define BUFFER_SIZE 256U

/* Buffer used to receive data from the console */
uint8_t buffer[BUFFER_SIZE];
uint8_t bufferIdx;

/* UART rx callback for continuous reception, byte by byte */
void rxCallback(void *driverState, uart_event_t event, void *userData)
{
    /* Unused parameters */
    (void)driverState;
    (void)userData;

    /* Check the event type */
    if (event == UART_EVENT_RX_FULL)
    {
        /* The reception stops when newline is received or the buffer is full */
        if ((buffer[bufferIdx] != '\n') && (bufferIdx != (BUFFER_SIZE - 2U)))
        {
            /* Update the buffer index and the rx buffer */
            bufferIdx++;
            LPUART_DRV_SetRxBuffer(INST_LPUART_1, &buffer[bufferIdx], 1U);
        }
    }
}


#define welcomeStr "This is an ADC example, it will show you the value converted"\
                   "\r\nfrom ADC1 Input 11 (or ADC0 Input 12 for EVB )\r\n"
#define headerStr  "ADC result: "

/* brief: Send a string to user via LPUART
 * param sourceStr: pointer to the array of characters
 *                  that you wish to send.
 * return:          None
 */
void print(const char *sourceStr)
{
    uint32_t bytesRemaining;

    /* Send data via LPUART */
    LPUART_DRV_SendData(INST_LPUART_1, (uint8_t *) sourceStr, strlen(sourceStr));
    /* Wait for transmission to be successful */
    while (LPUART_DRV_GetTransmitStatus(INST_LPUART_1, &bytesRemaining)
            != STATUS_SUCCESS)
    {
    }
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


	  /* Initialize LPUART instance */
	  LPUART_DRV_Init(INST_LPUART_1, &lpUartState1, &lpuart_1_InitConfig0);
	  /* Install the callback for rx events */
	  LPUART_DRV_InstallRxCallback(INST_LPUART_1, rxCallback, NULL);
	  /* Send a welcome message */
	  LPUART_DRV_SendDataBlocking(INST_LPUART_1, (uint8_t *)welcomeMsg, strlen(welcomeMsg), TIMEOUT);

    for(;;)
    {
    	OSIF_TimeDelay(1);


    	//PINS_DRV_TogglePins(LED_GPIO_PORT, 1 << LED1);

    	if(sysTick_1ms>=500)
    	{
    		sysTick_1ms=0;
    		LPUART_DRV_SendDataBlocking(INST_LPUART_1, (uint8_t *)welcomeMsg, strlen(welcomeMsg), TIMEOUT);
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
