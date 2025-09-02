/*
 * app.h
 *
 *  Created on: 2022¦~12¤ë26¤é
 *      Author: FVT20295
 */

#ifndef APP_H_
#define APP_H_

//==============================================================================
//                                 GENERAL
//==============================================================================


// Buffer RFRX
extern RFRX_FRAME_TS rts_rfrx_frame;
extern uint8_t rub_rfrx_channel;

extern uint8_t raub_app_random[16];

extern void app_random(uint8_t lub_random);

//Added by Toby for Immo Initialization
extern Configuration_St glConfiguration;

#endif /* APP_H_ */
