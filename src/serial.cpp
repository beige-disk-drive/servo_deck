/*********************************************************************
 *
 * NAME: serial.cpp
 *
 * DSCP: Serial manager
 *
*********************************************************************/

/*********************************************************************
 * INCLUDES
*********************************************************************/
#include "Arduino.h"
#include "dscrt.h"
#include "img.h"
#include "screen.h"
#include "serial.h"

/*********************************************************************
 * CONSTANTSS
*********************************************************************/
#define MSG_HDR_ID_SIZE ( sizeof( serial_msg_id_t32 ) )
                                    /* size of message ID           */
#define MSG_HDR_SIZE_SIZE \
                        ( sizeof( uint32_t ) )
                                    /* sizeof message size          */
#define MSG_HDR_ID_IDX  ( 0 )       /* index in header for ID       */
#define MSG_HDR_SZ_IDX  ( MSG_HDR_ID_SIZE )
                                    /* index in header for size     */
#define MSG_HDR_DATA_IDX \
                        ( MSG_HDR_ID_SIZE + MSG_HDR_SIZE_SIZE )
                                    /* index of data start          */

/*********************************************************************
 * VARIABLES
*********************************************************************/
uint8_t                 img_buf[ SCREEN_WIDTH * SCREEN_HEIGHT * sizeof( uint16_t ) ];
                                    /* image serial data buffer     */
uint32_t                img_buf_idx;/* index into image buffer      */
uint32_t                last_pkt_time;
                                    /* time last packet was rxed    */
uint8_t                 hdr_buf[ sizeof( serial_msg_hdr_t ) ];
                                    /* buffer for serial header data*/
serial_msg_hdr_t        pkt_hdr;    /* incoming packet header       */
uint8_t                 hdr_idx;    /* index in header buffer       */

/*********************************************************************
 * FUNCTIONS
*********************************************************************/

static void img_rx_post_proc
    (
    images_index_t8     idx,        /* image index                  */
    uint8_t           * ptr,        /* pointer to image             */
    uint32_t            size        /* image size                   */
    );

/*********************************************************************
 *
 * NAME: serial_init
 *
 * FUNC: Power up serial module
 *
*********************************************************************/

void serial_init
    (
    void
    )
{
/*--------------------------------------------------------------------
Open serial port
--------------------------------------------------------------------*/
Serial.begin( 115200 );

/*--------------------------------------------------------------------
Setup variables
--------------------------------------------------------------------*/
memset( img_buf, 0x00, sizeof( img_buf ) );
memset( hdr_buf, 0x00, sizeof( hdr_buf ) );
img_buf_idx = 0;
hdr_idx = 0;
last_pkt_time = millis();

}   /* serial_init() */

/*********************************************************************
 *
 * NAME: serial_prdc
 *
 * FUNC: Periodically process serial data
 *
*********************************************************************/

void serial_prdc
    (
    void
    )
{
/*--------------------------------------------------------------------
Local Variables
--------------------------------------------------------------------*/
uint32_t                prev_img_buf_idx;
                                    /* image buffer from last cycle */
char                    str[ 50 ];  /* message string               */
bool                    load_done;  /* load complete status         */

/*--------------------------------------------------------------------
Init Variables
--------------------------------------------------------------------*/
load_done = false;

/*--------------------------------------------------------------------
Track if new data is added
--------------------------------------------------------------------*/
prev_img_buf_idx = img_buf_idx;

/*--------------------------------------------------------------------
Check for incoming data
--------------------------------------------------------------------*/
while( Serial.available() > 0 )
    {
    /*----------------------------------------------------------------
    Read a byte
    ----------------------------------------------------------------*/
    char incomingByte = Serial.read();

    /*----------------------------------------------------------------
    Process header bytes
    ----------------------------------------------------------------*/
    if( hdr_idx < sizeof( hdr_buf ) )
        {
        hdr_buf[ hdr_idx ] = incomingByte;
        hdr_idx++;

        /*------------------------------------------------------------
        If the last byte of the header was processed pull out the ID
        and size
        ------------------------------------------------------------*/
        if( hdr_idx == sizeof( hdr_buf ) )
            {
            memcpy( &pkt_hdr, hdr_buf, sizeof( pkt_hdr ) );
            }
        }
    /*----------------------------------------------------------------
    Process message body
    ----------------------------------------------------------------*/
    else
        {
        /*------------------------------------------------------------
        Process incoming data based on ID
        ------------------------------------------------------------*/
        switch( pkt_hdr.id )
            {
            /*--------------------------------------------------------
            For image messages store into image buffer
            --------------------------------------------------------*/
            case SERIAL_MSG_ID_IMAGE_0:
            case SERIAL_MSG_ID_IMAGE_1:
            case SERIAL_MSG_ID_IMAGE_2:
            case SERIAL_MSG_ID_IMAGE_3:
                /*----------------------------------------------------
                Buffer incoming data
                ----------------------------------------------------*/
                img_buf[ img_buf_idx ] = incomingByte;
                img_buf_idx++;

                /*----------------------------------------------------
                If the size is reached process image and reset the
                serial processing
                ----------------------------------------------------*/
                if( img_buf_idx == pkt_hdr.size )
                    {
                    load_done = true;
                    img_rx_post_proc( ( pkt_hdr.id - SERIAL_MSG_ID_IMAGE_0 ), img_buf, img_buf_idx );
                    screen_show_msg( "load done" );
                    img_buf_idx = 0;
                    hdr_idx = 0;
                    }
                break;
            }
        }
    }

/*--------------------------------------------------------------------
Show debugging messages
--------------------------------------------------------------------*/
#if 0
if( prev_img_buf_idx != img_buf_idx && !load_done )
    {
    sprintf( str, "%d", img_buf_idx );
    screen_show_msg( str );
    }
#endif

}   /* serial_prdc() */


/*********************************************************************
 *
 * NAME: serial_send_but_press
 *
 * FUNC: Send button press message to the PC
 *
*********************************************************************/

void serial_send_but_press
    (
    images_index_t8     screen_idx, /* screen page number           */
    discrete_idx_t8     button_idx  /* button index                 */
    )
{
/*--------------------------------------------------------------------
Local Variables
--------------------------------------------------------------------*/
serial_btn_press_msg    msg;        /* serial message buffer        */

/*--------------------------------------------------------------------
Init Variables
--------------------------------------------------------------------*/
memset( &msg, 0x00, sizeof( msg ) );

/*--------------------------------------------------------------------
Pack message
--------------------------------------------------------------------*/
msg.hdr.id   = SERIAL_MSG_BTN_PRESS;
msg.hdr.size = 2;
msg.screen   = screen_idx;
msg.button   = button_idx;

/*--------------------------------------------------------------------
Send message
--------------------------------------------------------------------*/
Serial.write( (const char *)&msg, sizeof( msg ) );

}   /* serial_send_but_press() */


/*********************************************************************
 *
 * NAME: img_rx_post_proc
 *
 * FUNC: Process image recieves
 *
*********************************************************************/

static void img_rx_post_proc
    (
    images_index_t8     idx,        /* image index                  */
    uint8_t           * ptr,        /* pointer to image             */
    uint32_t            size        /* image size                   */
    )
{
#if WRITE_ENABLED
nonvol_write_image( idx, ptr, size );
#else
screen_show_image( ptr );
#endif
}   /* img_rx_post_proc() */
