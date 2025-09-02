/*
 * LCD.h
 *
 *  Created on: 2022¦~11¤ë17¤é
 *      Author: FVT20295
 */

#ifndef LCD_H_
#define LCD_H_


//-----------------------------------------------------------------------
// Variables
//-----------------------------------------------------------------------
//extern const unsigned char initLCD[8];
//extern const unsigned char upper_line[];
//volatile long count;
volatile bool pitIsrFlag[2];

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
