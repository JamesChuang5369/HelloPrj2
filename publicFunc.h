/*
 * lcd-1.h
 *
 *  Created on: 2022¦~11¤ë17¤é
 *      Author: FVT20295
 */

#ifndef LCD_1_H_
#define LCD_1_H_



#endif /* LCD_1_H_ */
extern void delay(unsigned long time);
extern void enable(void);
extern void lcd_init(void);
extern void SetUp(void);
extern void instruction (unsigned char x);
extern void lcd_data(unsigned char x);
extern void text (unsigned char *b);
extern void info(unsigned char x);
extern void LCD_Pin_Enable(void);
extern void pit_Init(void);
