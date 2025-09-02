/*
 * board.h
 *
 *  Created on: 2022¦~11¤ë17¤é
 *      Author: FVT20295
 */

#ifndef BOARD_H_
#define BOARD_H_

#endif /* BOARD_H_ */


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

#define EVB

#ifdef EVB
    #define ADC_INSTANCE    0UL
    #define ADC_CHN         ADC_INPUTCHAN_EXT12
    #define ADC_VREFH       5.0f
    #define ADC_VREFL       0.0f
#else
    #define ADC_INSTANCE    1UL
    #define ADC_CHN         ADC_INPUTCHAN_EXT10
    #define ADC_VREFH       5.0f
    #define ADC_VREFL       0.0f
#endif

/* lcd mapping */

#define lcdEN_PORT 	PTD
#define lcdEN_Pins 	14
#define lcdRS_PORT 	PTD
#define lcdRS_Pins 	13
#define lcdD7_PORT 	PTC
#define lcdD7_Pins	11
#define lcdD6_PORT 	PTC
#define lcdD6_Pins	10
#define lcdD5_PORT 	PTB
#define lcdD5_Pins	11
#define lcdD4_PORT 	PTB
#define lcdD4_Pins	10

#define LCD_ENABLE_EN (PINS_DRV_ClearPins(lcdEN_PORT, 1 << lcdEN_Pins)) /*!< Enable target LCD Enable */
#define LCD_RS_EN (PINS_DRV_ClearPins(lcdRS_PORT, 1 << lcdRS_Pins)) /*!< Enable target LCD RS */
#define LCD_D7_EN (PINS_DRV_ClearPins(lcdD7_PORT, 1 << lcdD7_Pins)) /*!< Enable target LCD D7*/
#define LCD_D6_EN (PINS_DRV_ClearPins(lcdD6_PORT, 1 << lcdD6_Pins)) /*!< Enable target LCD D6*/
#define LCD_D5_EN (PINS_DRV_ClearPins(lcdD5_PORT, 1 << lcdD5_Pins)) /*!< Enable target LCD D5*/
#define LCD_D4_EN (PINS_DRV_ClearPins(lcdD4_PORT, 1 << lcdD4_Pins)) /*!< Enable target LCD D4*/
//
#define LCD_EN_OFF (PINS_DRV_ClearPins(lcdEN_PORT, 1 << lcdEN_Pins)) /*!< Turn off target LCD Enable */
#define LCD_RS_OFF (PINS_DRV_ClearPins(lcdRS_PORT, 1 << lcdRS_Pins)) /*!< Turn off target LCD RS */
#define LCD_D7_OFF (PINS_DRV_ClearPins(lcdD7_PORT, 1 << lcdD7_Pins)) /*!< Turn off target LCD D7*/
#define LCD_D6_OFF (PINS_DRV_ClearPins(lcdD6_PORT, 1 << lcdD6_Pins)) /*!< Turn off target LCD D6*/
#define LCD_D5_OFF (PINS_DRV_ClearPins(lcdD5_PORT, 1 << lcdD5_Pins)) /*!< Turn off target LCD D5*/
#define LCD_D4_OFF (PINS_DRV_ClearPins(lcdD4_PORT, 1 << lcdD4_Pins)) /*!< Turn off target LCD D4*/
//
#define LCD_EN_ON (PINS_DRV_SetPins(lcdEN_PORT, 1 << lcdEN_Pins)) /*!< Turn on target LCD Enable */
#define LCD_RS_ON (PINS_DRV_SetPins(lcdRS_PORT, 1 << lcdRS_Pins)) /*!< Turn on target LCD RS */
#define LCD_D7_ON (PINS_DRV_SetPins(lcdD7_PORT, 1 << lcdD7_Pins)) /*!< Turn on target LCD D7 */
#define LCD_D6_ON (PINS_DRV_SetPins(lcdD6_PORT, 1 << lcdD6_Pins)) /*!< Turn on target LCD D6 */
#define LCD_D5_ON (PINS_DRV_SetPins(lcdD5_PORT, 1 << lcdD5_Pins)) /*!< Turn on target LCD D5 */
#define LCD_D4_ON (PINS_DRV_SetPins(lcdD4_PORT, 1 << lcdD4_Pins)) /*!< Turn on target LCD D4 */


