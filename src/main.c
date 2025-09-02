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
#include "helper_functions.h"
#include <stdint.h>
#include "board.h"
#include "publicFunc.h"
#include "publicVar.h"
#include "LCD.h"
#include "ADC.h"

#define _testPIN_Toggle {PINS_DRV_TogglePins(PTE, 1 << 16);}

uint8_t ledRequested = (uint8_t)LED0_CHANGE_REQUESTED;
uint16_t timeCnt=0;
uint16_t sysTick_1ms=0;
uint16_t cnt=0;
////==============================================================================
//// Public Types
////==============================================================================
#define TaskTAB_NUM  6 //任務數量

////
TaskTimTypeDef TaskTimTab[TaskTAB_NUM] =
{
  {1, 0, 3000,      *Task00},          //Task00 3000數值是設定的定時目標值，如果覺得反應過慢，可以將此值設定小
  {1, 0, 300,       *Task01},          //Task01
  {1, 0, 30,        *Task02},          //Task02
  {1, 0, 3,         *Task03},          //Task03
  {1, 0, 3,          *Task04},          //Task04
  {1, 0, 0xFFFFFFFF, *Task05},          //Task05
};

/* LPIT channel used */
#define LPIT_CHANNEL        0UL
#define LPIT_Channel_IRQn   LPIT0_Ch0_IRQn
#define LPUART_INIT			lpuart_2_InitConfig0



/*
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
//		PINS_DRV_TogglePins(PTE, 1 << 16);
		_testPIN_Toggle;
	    for(uint8_t i=0; i<TaskTAB_NUM; i++)
	    {
	      if(TaskTimTab[i].flag == 1)
	      {
	        if(TaskTimTab[i].numcount< TaskTimTab[i].target)
	        	TaskTimTab[i].numcount++;
	        else
	        {
	        	TaskTimTab[i].flag = 0;
	        	TaskTimTab[i].numcount=0;
	        }
	      }
	    }
	}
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


// COPY FROM CAN_test1
/******************************************************************************
 * Function prototypes
 ******************************************************************************/
void buttonISR(void);
void GPIOInit(void);

/* User includes */

/******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * Button interrupt handler
 */
void buttonISR(void)
{
    /* Check if one of the buttons was pressed */
    uint32_t buttonsPressed = PINS_DRV_GetPortIntFlag(BTN_PORT) &
                                           ((1 << BTN1_PIN) | (1 << BTN2_PIN));
    bool sendFrame = false;

    if(buttonsPressed != 0)
    {

        /* Set FlexCAN TX value according to the button pressed */
        switch (buttonsPressed)
        {
            case (1 << BTN1_PIN):
                ledRequested = LED0_CHANGE_REQUESTED;
                sendFrame = true;
                /* Clear interrupt flag */
                PINS_DRV_ClearPinIntFlagCmd(BTN_PORT, BTN1_PIN);
                break;
            case (1 << BTN2_PIN):
                ledRequested = LED1_CHANGE_REQUESTED;
                sendFrame = true;
                /* Clear interrupt flag */
                PINS_DRV_ClearPinIntFlagCmd(BTN_PORT, BTN2_PIN);
                break;
            default:
                PINS_DRV_ClearPortIntFlagCmd(BTN_PORT);
                break;
        }

        if (sendFrame)
        {
            /* Set information about the data to be sent
             *  - Standard message ID
             *  - Bit rate switch enabled to use a different bitrate for the data segment
             *  - Flexible data rate enabled
             *  - Use zeros for FD padding
             */
            can_buff_config_t buffCfg =  {
                .enableFD = true,
                .enableBRS = true,
                .fdPadding = 0U,
                .idType = CAN_MSG_ID_STD,
                .isRemote = false
            };

            /* Configure TX buffer with index TX_MAILBOX*/
            CAN_ConfigTxBuff(&can_pal1_instance, TX_MAILBOX, &buffCfg);

            /* Prepare message to be sent */
            can_message_t message = {
                .cs = 0U,
                .id = TX_MSG_ID,
                .data[0] = ledRequested,
                .length = 9U
            };

            /* Send the information via CAN */
            CAN_Send(&can_pal1_instance, TX_MAILBOX, &message);
        }
    }
}



/*
 * @brief Function which configures the LEDs and Buttons
 */
void GPIOInit(void)
{
//    /* Output direction for LEDs */
//   PINS_DRV_SetPinsDirection(GPIO_PORT, (1 << LED1) | (1 << LED0));
//
//    /* Set Output value LEDs */
//    PINS_DRV_ClearPins(GPIO_PORT, (1 << LED1) | (1 << LED0));
//
//    /* Setup button pin */
//    PINS_DRV_SetPinsDirection(BTN_GPIO, ~((1 << BTN1_PIN)|(1 << BTN2_PIN)));

    /* Setup button pins interrupt */
    PINS_DRV_SetPinIntSel(BTN_PORT, BTN1_PIN, PORT_INT_RISING_EDGE);
    PINS_DRV_SetPinIntSel(BTN_PORT, BTN2_PIN, PORT_INT_RISING_EDGE);

    /* Install buttons ISR */
    INT_SYS_InstallHandler(BTN_PORT_IRQn, &buttonISR, NULL);

    /* Enable buttons interrupt */
    INT_SYS_EnableIRQ(BTN_PORT_IRQn);
}


/*!
  \brief The main function for the project.
  \details The startup initialization sequence is the following:
 * - __start (startup asm routine)
 * - __init_hardware()
 * - main()
 *     - Common_Init()
 *     - Peripherals_Init()
*/

int main(void)
{
    /* Write your code here */
	  status_t error;

	/* Enable the floating point unit */
	enableFPU();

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

    /* Do the initializations required for this application */
	   /* Do the initializations required for this application */
	    GPIOInit();

	lcd_init();
	LPIT_Init();

	ADC0_init();
	ADC1_init();

	/* Initialize LPUART instance */
	LPUART_DRV_Init(INST_LPUART_1, &lpUartState1, &lpuart_1_InitConfig0);
	/* Install the callback for rx events */
	LPUART_DRV_InstallRxCallback(INST_LPUART_1, rxCallback, NULL);
	/* Send a welcome message */
	LPUART_DRV_SendDataBlocking(INST_LPUART_1, (uint8_t *)welcomeMsg, strlen(welcomeMsg), TIMEOUT);

	/* Send a welcome message via LPUART */
	print(welcomeStr);

    CAN_Init(&can_pal1_instance, &can_pal1_Config0);

    /* Set information about the data to be sent
     *  - Standard message ID
     *  - Bit rate switch enabled to use a different bitrate for the data segment
     *  - Flexible data rate enabled
     *  - Use zeros for FD padding
     */
    can_buff_config_t buffCfg =  {
        .enableFD = true,
        .enableBRS = true,
        .fdPadding = 0U,
        .idType = CAN_MSG_ID_STD,
        .isRemote = false
    };

    /* Configure RX buffer with index RX_MAILBOX */
    CAN_ConfigRxBuff(&can_pal1_instance, RX_MAILBOX, &buffCfg, RX_MSG_ID);


    for(;;)
    {
        for(uint8_t i=0; i<TaskTAB_NUM; i++)
        {
            if(TaskTimTab[i].flag == 0)
            {
                TaskTimTab[i].flag  = 1;
                TaskTimTab[i].numcount= 0;
                TaskTimTab[i].fun();
            }
        }
        //PINS_DRV_TogglePins(LED_PORT, 1 << Red_LED);

    	if(sysTick_1ms>=500)
    	{
            PINS_DRV_ClearPins(GPIO_PORT, (1 << LED0));
    		sysTick_1ms=0;
    		//LPUART_DRV_SendDataBlocking(INST_LPUART_1, (uint8_t *)welcomeMsg, strlen(welcomeMsg), TIMEOUT);
    		ADC0_READ();
    		ADC1_READ();

    		instruction(0xC0); //Second line
    		text((unsigned char *)&"ADC1=");
    		text((unsigned char *)&msg);
    		text((unsigned char *)&"V    ");
            PINS_DRV_SetPins(GPIO_PORT, (1 << LED0));

//			switch(timeCnt)
//			{
//				case 0:
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
//					timeCnt++;
//					break;
//				case 2:
//					  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
//					timeCnt++;
//					break;
//				case 4:
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
//					  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
//					timeCnt++;
//					break;
//				case 6:
//					  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
//					  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Green_LED);
//					timeCnt++;
//					break;
//				case 8:
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
//					  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
//					timeCnt++;
//					break;
//				case 10:
//					  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Blue_LED);
//					  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
//					timeCnt++;
//					break;
//				case 12:
//					  PINS_DRV_ClearPins(LED_PORT, 1 << Red_LED);
//					  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
//					  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
//					timeCnt++;
//					break;
//				case 14:
//					  PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
//					  PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
//					  PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
//					timeCnt++;
//					break;
//				default:
//					PINS_DRV_SetPins(LED_PORT, 1 << Red_LED);
//					PINS_DRV_SetPins(LED_PORT, 1 << Blue_LED);
//					PINS_DRV_SetPins(LED_PORT, 1 << Green_LED);
//					timeCnt++;
//					if(timeCnt>=14)
//						timeCnt=0;
//			}
    	}

        /* Define receive buffer */
        can_message_t recvMsg;

        /* Start receiving data in RX_MAILBOX. */
        CAN_Receive(&can_pal1_instance, RX_MAILBOX, &recvMsg);

        /* Wait until the previous FlexCAN receive is completed */


//        while(CAN_GetTransferStatus(&can_pal1_instance, RX_MAILBOX) == STATUS_BUSY);
//			/* Check the received message ID and payload */
//			if((recvMsg.data[0] == LED0_CHANGE_REQUESTED) && (recvMsg.id == RX_MSG_ID))
//			{
//				/* Toggle output value LED0 */
//				PINS_DRV_TogglePins(GPIO_PORT, (1 << LED0));
//			}
//			else if((recvMsg.data[0] == LED1_CHANGE_REQUESTED) && (recvMsg.id == RX_MSG_ID))
//			{
//				/* Toggle output value LED1 */
//				PINS_DRV_TogglePins(GPIO_PORT, (1 << LED1));
//			}
        //}

//	        if(CAN_GetTransferStatus(&can_pal1_instance, RX_MAILBOX) != STATUS_BUSY)
//	        {
//				/* Check the received message ID and payload */
//				if((recvMsg.data[0] == LED0_CHANGE_REQUESTED) && (recvMsg.id == RX_MSG_ID))
//				{
//					/* Toggle output value LED0 */
//					PINS_DRV_TogglePins(GPIO_PORT, (1 << LED0));
//				}
//				else if((recvMsg.data[0] == LED1_CHANGE_REQUESTED) && (recvMsg.id == RX_MSG_ID))
//				{
//					/* Toggle output value LED1 */
//					PINS_DRV_TogglePins(GPIO_PORT, (1 << LED1));
//				}
//	        }
    }
    return exit_code;
}

/* END main */
/*!
** @}
*/
