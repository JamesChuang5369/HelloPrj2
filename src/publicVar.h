/*
 * externVar.h
 *
 *  Created on: 2022年11月17日
 *      Author: FVT20295
 */

#ifndef PUBLICVAR_H_
#define PUBLICVAR_H_

//********************************************************************************
//* Included Header Files
//********************************************************************************

//********************************************************************************
//* Typedef Definitions
//********************************************************************************
typedef struct
{
	uint8_t 	flag;  			//定時標誌
	uint32_t 	numcount;		//按照定時中斷進行計數
	uint32_t 	target;  		//設定的定時目標數值
	int(*fun)(void);			//設定定時執行的目標任務函式
}TaskTimTypeDef;

////==============================================================================
//// Exported Global Constant Declarations
//// - Note: Each declaration should be preceded by "extern" keyword
////==============================================================================
//extern const uint8_t  upper_line[];
//extern const uint8_t  lower_line[];
//
//extern const unsigned char  initLCD[8];
//extern volatile long count;
//
///* Extern functions for timers */
#endif /* PUBLICVAR_H_ */
