/*
 * publicFunc.h
 *
 *  Created on: 2022年12月29日
 *      Author: FVT20295
 */

#ifndef PUBLICFUNC_H_
#define PUBLICFUNC_H_

//==============================================================================
// Public functions Declarations
//==============================================================================

/* Basic Functions */
/*MdmSendTimTab任務函式預設週期,單位5ms,TIM7*/

//
extern int Task00(void);//按照結構體的函式模板（int(*fun)(void);）寫任務函式
extern int Task01(void);
extern int Task02(void);
extern int Task03(void);
extern int Task04(void);
extern int Task05(void);


#endif /* PUBLICFUNC_H_ */
