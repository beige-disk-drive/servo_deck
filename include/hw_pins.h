/*********************************************************************
 *
 * NAME: serial.h
 *
 * DSCP: Serial processing declarations
 *
*********************************************************************/

#ifndef SERIAL_H
#define SERIAL_H

/*********************************************************************
 * INCLUDES
*********************************************************************/
#include "Arduino.h"

/*********************************************************************
 * CONSTANTSS
*********************************************************************/

/*----------------------------------------------------------
HW Pin allications
----------------------------------------------------------*/
#define SW_LEFT         ( 15 )      /* left button          */
#define SW_CENTER       ( 14 )      /* center button        */
#define SW_RIGHT        ( 13 )      /* right button         */
#define SW_EXT_1        ( 11 )      /* discrete 1           */
#define SW_EXT_2        ( 10 )      /* discrete 2           */
#define SW_EXT_3        ( 9 )       /* discrete 3           */
#define SW_EXT_4        ( 8 )       /* discrete 4           */
#define SW_EXT_5        ( 7 )       /* discrete 5           */
#define SW_EXT_6        ( 6 )       /* discrete 6           */
#define SCREEN_INT_CS   ( 20 )      /* internal screen CS   */
#define SCREEN_1_CS     ( 22 )      /* external screen 1 CS */
#define SCREEN_2_CS     ( 26 )      /* external screen 2 CS */
#define SCREEN_3_CS     ( 27 )      /* external screen 3 CS */
#define SCREEN_4_CS     ( 28 )      /* external screen 4 CS */
#define SCREEN_5_CS     ( 17 )      /* external screen 5 CS */
#define SCREEN_6_CS     ( 16 )      /* external screen 6 CS */
#define SCREEN_DC       ( 21 )      /* Screen data/command  */
#define SCREEN_MOSI     ( 19 )      /* Screen MOSI          */
#define SCREEN_SCLK     ( 18 )      /* Screen Clock         */

#endif /* SERIAL_H */
