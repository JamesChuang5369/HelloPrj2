/*
 * ADC.h
 *
 *  Created on: 2022¦~12¤ë29¤é
 *      Author: FVT20295
 */

#ifndef ADC_H_
#define ADC_H_


#define welcomeStr "This is an ADC example, it will show you the value converted"\
                   "\r\nfrom ADC1 Input 11 (or ADC0 Input 12 for EVB )\r\n"
#define headerStr  "ADC result: "

extern void ADC0_init(void);
extern void ADC1_init(void);
extern void ADC0_READ(void);
extern void ADC1_READ(void);

extern uint16_t adc0RawValue;
extern uint16_t adc0Max;
extern float adc0Value;
//
extern uint16_t adc1RawValue;
extern uint16_t adc1Max;
extern float adc1Value;
//
///* Buffer used to store processed data for serial communication */
extern uint8_t msg[];

#endif /* ADC_H_ */
