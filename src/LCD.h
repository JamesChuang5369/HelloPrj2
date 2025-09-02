/*
 * LCD.h
 *
 *  Created on: 2022¦~11¤ë17¤é
 *      Author: FVT20295
 */

#ifndef LCD_H_
#define LCD_H_

//==============================================================================
// Exported Global Constant Declarations
// - Note: Each declaration should be preceded by "extern" keyword
//==============================================================================
extern const uint8_t  upper_line[];
extern const uint8_t  lower_line[];

extern const unsigned char  initLCD[8];
extern volatile long count;

//-----------------------------------------------------------------------
// Macros
//-----------------------------------------------------------------------
#define 	BOARD_PIT_INSTANCE  	0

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

//#include <pins_gpio_hw_access.h>
//#include <pins_port_hw_access.h>

//-----------------------------------------------------------------------
// Function Prototypes
//-----------------------------------------------------------------------
void delay(unsigned long time);
void enable(void);
void lcd_init(void);
void SetUp(void);
void instruction(unsigned char x);
void lcd_data(unsigned char x);
void text(unsigned char *b);
void info(unsigned char x);
void LCD_Pin_Enable(void);
void pit_Init(void);

#endif /* LCD_H_ */
