/*********************************************************************
 *
 * NAME: dscrt.cpp
 *
 * DSCP: Screen manager
 *
*********************************************************************/

/*********************************************************************
 * INCLUDES
*********************************************************************/
#include "arduino.h"
#include "dscrt.h"
#include "hw_pins.h"

/*********************************************************************
 * CONSTANTSS
*********************************************************************/
#define HIGH    ( 1 )
#define LOW     ( 0 )

#define DBNC_TIME       ( 50 )
#define LONG_PRESS_TIME ( 500 )

static const uint8_t    dscrt_pins[] = { SW_LEFT,
                                         SW_CENTER,
                                         SW_RIGHT,
                                         SW_EXT_1,
                                         SW_EXT_2,
                                         SW_EXT_3,
                                         SW_EXT_4,
                                         SW_EXT_5,
                                         SW_EXT_6 };
                                    /* discrete input pins          */


/*********************************************************************
 * VARIABLES
*********************************************************************/
static dscrt_cb_type    dscrt_cb[ DSCRT_NUM_DSCRTS ];
                                    /* discrete control block       */

/*********************************************************************
 * FUNCTIONS
*********************************************************************/

/*********************************************************************
 *
 * NAME: dscrt_get_latch_state
 *
 * FUNC: Return the latched state
 *
*********************************************************************/

bool dscrt_get_latch_state
    (
    discrete_idx_t8     dscrt_idx   /* index of discrete to check   */
    )
{
/*----------------------------------------------------------
Local variables
----------------------------------------------------------*/
bool                    ret_val;    /* return value                 */

/*----------------------------------------------------------
error check input
----------------------------------------------------------*/
if( dscrt_idx > DSCRT_NUM_DSCRTS )
    {
    return( false );
    }

/*----------------------------------------------------------
Store off the latch value, clear it, and return it
----------------------------------------------------------*/
ret_val = dscrt_cb[ dscrt_idx ].fall_edge;
dscrt_cb[ dscrt_idx ].fall_edge = false;

return( ret_val );

}   /* dscrt_get_latch_state() */

/*********************************************************************
 *
 * NAME: dscrt_get_long_press_state
 *
 * FUNC: Return the latched state
 *
*********************************************************************/

bool dscrt_get_long_press_state
    (
    discrete_idx_t8     dscrt_idx   /* index of discrete to check   */
    )
{
/*----------------------------------------------------------
Local variables
----------------------------------------------------------*/
bool                    ret_val;    /* return value                 */

/*----------------------------------------------------------
error check input
----------------------------------------------------------*/
if( dscrt_idx > DSCRT_NUM_DSCRTS )
    {
    return( false );
    }

/*----------------------------------------------------------
Store off the latch value, clear it, and return it
----------------------------------------------------------*/
ret_val = dscrt_cb[ dscrt_idx ].long_press;
dscrt_cb[ dscrt_idx ].long_press = false;

return( ret_val );

}   /* dscrt_get_long_press_state() */

/*********************************************************************
 *
 * NAME: dscrt_init
 *
 * FUNC: Discrete steup function
 *
*********************************************************************/

void dscrt_init
    (
    void
    )
{
/*----------------------------------------------------------
Local variables
----------------------------------------------------------*/
uint8_t                 i;          /* loop index                   */

/*----------------------------------------------------------
Setup all the pins
----------------------------------------------------------*/
for( i = 0; i < DSCRT_NUM_DSCRTS; i++ )
    {
    pinMode( dscrt_pins[ i ], INPUT_PULLUP );
    }

/*----------------------------------------------------------
Setup control block
----------------------------------------------------------*/
memset( dscrt_cb, 0x00, sizeof( dscrt_cb ) );

}   /* dscrt_init() */


/*********************************************************************
 *
 * NAME: dscrt_updt
 *
 * FUNC: Discrete periodic function
 *
*********************************************************************/

void dscrt_updt
    (
    void
    )
{
/*----------------------------------------------------------
Local variables
----------------------------------------------------------*/
uint8_t                 i;          /* loop index                   */
bool                    crnt_dscrt_status;
                                    /* read in discrete value       */
/*----------------------------------------------------------
Loop over all discretes
----------------------------------------------------------*/
for( i = 0; i < DSCRT_NUM_DSCRTS; i++ )
    {
    /*------------------------------------------------------
    Read in current discrete and invert becuase the discrete
    is active when grounded
    ------------------------------------------------------*/
    crnt_dscrt_status = ( false == digitalRead( dscrt_pins[ i ] ) );

    /*------------------------------------------------------
    Debounce the discrete
    ------------------------------------------------------*/
    if( ( crnt_dscrt_status != dscrt_cb[ i ].state )
     && ( ( millis() - dscrt_cb[ i ].chng_time ) > DBNC_TIME ) )
        {
        /*--------------------------------------------------
        Store off the edges of the discrete
        --------------------------------------------------*/
        if( millis() - dscrt_cb[ i ].chng_time <= LONG_PRESS_TIME )
            {
            if( crnt_dscrt_status )
                {
                dscrt_cb[ i ].rise_edge = true;
                }
            else
                {
                dscrt_cb[ i ].fall_edge = true;
                }
            }

        /*--------------------------------------------------
        Reset tracker
        --------------------------------------------------*/
        dscrt_cb[ i ].state = crnt_dscrt_status;
        dscrt_cb[ i ].chng_time = millis();
        }

    /*------------------------------------------------------
    look for long press
    ------------------------------------------------------*/
    if( ( millis() - dscrt_cb[ i ].chng_time > LONG_PRESS_TIME )
     && ( crnt_dscrt_status )
     && ( dscrt_cb[ i ].long_press_processed ) )
        {
        dscrt_cb[ i ].long_press_processed = false;
        dscrt_cb[ i ].long_press = true;
        }
    else if( !crnt_dscrt_status )
        {
        dscrt_cb[ i ].long_press_processed = true;
        }
    }

}   /* dscrt_updt() */
