/*
 * ADC.c
 *
 *  Created on: 2022¦~12¤ë29¤é
 *      Author: FVT20295
 */
#include "sdk_project_config.h"
#include "board.h"
#include "ADC.h"



uint16_t adc0RawValue;
uint16_t adc0Max;
float adc0Value;

uint16_t adc1RawValue;
uint16_t adc1Max;
float adc1Value;

/* Buffer used to store processed data for serial communication */
uint8_t msg[255] =
{ 0, };

void ADC0_init(void)
{
	/* Get ADC max value from the resolution */
	if (ADC_0_ConvConfig0.resolution == ADC_RESOLUTION_8BIT)
		adc0Max = (uint16_t) (1 << 8);
	else if (ADC_0_ConvConfig0.resolution == ADC_RESOLUTION_10BIT)
		adc0Max = (uint16_t) (1 << 10);
	else
		adc0Max = (uint16_t) (1 << 12);

	/* Configure and calibrate the ADC converter
	 *  -   See ADC component for the configuration details
	 */

	DEV_ASSERT(ADC_0_ChnConfig0.channel == ADC0_CHN);

	ADC_DRV_ConfigConverter(ADC0_INSTANCE, &ADC_0_ConvConfig0);
	ADC_DRV_AutoCalibration(ADC0_INSTANCE);
}

void ADC1_init(void)
{
	/* Get ADC max value from the resolution */
	if (ADC_1_ConvConfig0.resolution == ADC_RESOLUTION_8BIT)
		adc1Max = (uint16_t) (1 << 8);
	else if (ADC_1_ConvConfig0.resolution == ADC_RESOLUTION_10BIT)
		adc1Max = (uint16_t) (1 << 10);
	else
		adc1Max = (uint16_t) (1 << 12);

	/* Configure and calibrate the ADC converter
	 *  -   See ADC component for the configuration details
	 */

	DEV_ASSERT(ADC_1_ChnConfig0.channel == ADC1_CHNN);

	ADC_DRV_ConfigConverter(ADC1_INSTANCE, &ADC_1_ConvConfig0);
	ADC_DRV_AutoCalibration(ADC1_INSTANCE);
}

void ADC0_READ(void)
{
	/* Configure ADC channel and software trigger a conversion */
	ADC_DRV_ConfigChan(ADC0_INSTANCE, 0U, &ADC_0_ChnConfig0);
	/* Wait for the conversion to be done */
	ADC_DRV_WaitConvDone(ADC0_INSTANCE);
	/* Store the channel result into a local variable */
	ADC_DRV_GetChanResult(ADC0_INSTANCE, 0U, &adc0RawValue);

	/* Process the result to get the value in volts */
	adc0Value = ((float) adc0RawValue / adc0Max) * (ADC_VREFH - ADC_VREFL);
	/* And convert it to string */
	floatToStr(&adc0Value, msg, 5);

	/* Send the result to the user via LPUART */
	print(headerStr);
	print(msg);
	print(" V\r\n");
}

void ADC1_READ(void)
{
	/* Configure ADC channel and software trigger a conversion */
	ADC_DRV_ConfigChan(ADC1_INSTANCE, 0U, &ADC_1_ChnConfig0);
	/* Wait for the conversion to be done */
	ADC_DRV_WaitConvDone(ADC1_INSTANCE);
	/* Store the channel result into a local variable */
	ADC_DRV_GetChanResult(ADC1_INSTANCE, 0U, &adc1RawValue);

	/* Process the result to get the value in volts */
	adc1Value = ((float) adc1RawValue / adc1Max) * (ADC_VREFH - ADC_VREFL);
	/* And convert it to string */
	floatToStr(&adc1Value, msg, 5);

	/* Send the result to the user via LPUART */
	print(headerStr);
	print(msg);
	print(" V\r\n");
}
