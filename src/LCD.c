/*
 * LCD.c
 *
 *  Created on: 2022¦~11¤ë17¤é
 *      Author: FVT20295
 */

//-----------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------
/* Including necessary configuration files. */
#include "sdk_project_config.h"
#include "board.h"
#include "lcd.h"
#include "publicVar.h"

//-----------------------------------------------------------------------
// Variables
//-----------------------------------------------------------------------

volatile bool pitIsrFlag[2];
//
const uint8_t upper_line[] = "KL25Z 16x2 LCD";
const uint8_t lower_line[] = "Using KSDK 1.3";

const uint8_t initLCD[8]={0x02, 0x28, 0x0C,0x06,0x01,0x00};
volatile long 		 count;

//-----------------------------------------------------------------------
// Function Prototypes
//-----------------------------------------------------------------------

void lcd_init(){

    LCD_Pin_Enable(); 	// Enable pins
//
//
	delay(100); 		//Display initialization
//
	SetUp();
//
	instruction(0x80); //First line
	text((unsigned char *)&upper_line[0]);
//
	instruction(0xC0); //Second line
	text((unsigned char *)&lower_line[0]);
//
	instruction(0x0F); //Cursor on blinking
}

//-----------------------------------------------------------------------

void enable(void){
	LCD_EN_ON;
	delay(4);
	LCD_EN_OFF;
}

//-----------------------------------------------------------------------
void LCD_Pin_Enable(void){
//	LCD_ENABLE_EN;
//	LCD_RS_EN;
//	LCD_D7_EN;
//	LCD_D6_EN;
//	LCD_D5_EN;
//	LCD_D4_EN;
}


void SetUp(){
	unsigned char a = 0;

	while(initLCD[a])
		{
			instruction(initLCD[a]);
			a++;
		}
}

//-----------------------------------------------------------------------

void instruction(unsigned char x){
		LCD_RS_OFF;

		lcd_data(x&0xF0);
		enable();

		lcd_data((x<<4)&0xF0);
		enable();
}

//-----------------------------------------------------------------------

void lcd_data(unsigned char x)
{
	//Bit 7
	if (x&0x80)
	{
	  LCD_D7_ON;
	}
	else
	{
	  LCD_D7_OFF;
	}

	//Bit 6
	if (x&0x40)
	{
	  LCD_D6_ON;
	}
	else
	{
	  LCD_D6_OFF;
	}

	//Bit 5
	if (x&0x20)
	{
	  LCD_D5_ON;
	}
	else
	{
	  LCD_D5_OFF;
	}

	//Bit 4
	if (x&0x10)
	{
	  LCD_D4_ON;
	}
	else
	{
	  LCD_D4_OFF;
	}
}

//-----------------------------------------------------------------------

void text (unsigned char *b){
	while(*b)
	{
		info(*b);
		b++;
	}
}

//-----------------------------------------------------------------------

void info(unsigned char x)
{
	if (x == 0xF1) x = 238;

	LCD_RS_ON;

	lcd_data( x & 0xF0 );
	enable();

	lcd_data( (x<<4)&0xF0 );
	enable();
}

//-----------------------------------------------------------------------

void delay(unsigned long time){
	OSIF_TimeDelay(time);
}
