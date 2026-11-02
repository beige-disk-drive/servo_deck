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
#include "nonvol.h"

/*********************************************************************
 * CONSTANTS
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
uint8_t                 data_buf[ SCREEN_WIDTH * SCREEN_HEIGHT * sizeof( uint16_t ) ];
                                    /* serial data buffer, sized to */
                                    /* hold an image                */
uint32_t                data_buf_idx;
                                    /* index into image buffer      */
uint32_t                last_pkt_time;
                                    /* time last packet was rxed    */
uint8_t                 hdr_buf[ sizeof( serial_msg_hdr_t ) ];
                                    /* buffer for serial header data*/
serial_msg_hdr_t        pkt_hdr;    /* incoming packet header       */
uint8_t                 hdr_idx;    /* index in header buffer       */
screen_button_labels_type
                        screen_config;
                                    /* screen button config         */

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
memset( data_buf, 0x00, sizeof( data_buf ) );
memset( hdr_buf, 0x00, sizeof( hdr_buf ) );
memset( &screen_config, 0x00, sizeof( screen_config ) );
data_buf_idx = 0;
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
uint32_t                num_images; /* number of images in config   */

/*--------------------------------------------------------------------
Init Variables
--------------------------------------------------------------------*/
load_done = false;

/*--------------------------------------------------------------------
Track if new data is added
--------------------------------------------------------------------*/
prev_img_buf_idx = data_buf_idx;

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
            memset( &data_buf, 0x00, sizeof( data_buf ) );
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
                data_buf[ data_buf_idx ] = incomingByte;
                data_buf_idx++;

                /*----------------------------------------------------
                If the size is reached process image and reset the
                serial processing
                ----------------------------------------------------*/
                if( data_buf_idx == pkt_hdr.size )
                    {
                    load_done = true;
                    img_rx_post_proc( ( pkt_hdr.id - SERIAL_MSG_ID_IMAGE_0 ), data_buf, data_buf_idx );
                    data_buf_idx = 0;
                    hdr_idx = 0;
                    }
                break;

            /*--------------------------------------------------------
            Process incoming button config messages
            --------------------------------------------------------*/
            case SERIAL_MSG_CFG_PAGE_0_LEFT:
            case SERIAL_MSG_CFG_PAGE_0_CENTER:
            case SERIAL_MSG_CFG_PAGE_0_RIGHT:
            case SERIAL_MSG_CFG_PAGE_1_LEFT:
            case SERIAL_MSG_CFG_PAGE_1_CENTER:
            case SERIAL_MSG_CFG_PAGE_1_RIGHT:
            case SERIAL_MSG_CFG_PAGE_2_LEFT:
            case SERIAL_MSG_CFG_PAGE_2_CENTER:
            case SERIAL_MSG_CFG_PAGE_2_RIGHT:
            case SERIAL_MSG_CFG_PAGE_3_LEFT:
            case SERIAL_MSG_CFG_PAGE_3_CENTER:
            case SERIAL_MSG_CFG_PAGE_3_RIGHT:
                /*----------------------------------------------------
                Buffer incoming data
                ----------------------------------------------------*/
                data_buf[ data_buf_idx ] = incomingByte;
                data_buf_idx++;

                /*----------------------------------------------------
                If the size is reached process image and reset the
                serial processing
                ----------------------------------------------------*/
                if( data_buf_idx == pkt_hdr.size )
                    {
                    //snprintf( str, sizeof( str ), "%d %s", pkt_hdr.id, data_buf );
                    //screen_show_msg( str );

                    /*------------------------------------------------
                    Store off the string based on the button and
                    screen index. This leverages the message IDs
                    being in order.
                    ------------------------------------------------*/
                    strcpy( &screen_config.labels[ ( pkt_hdr.id - SERIAL_MSG_CFG_PAGE_0_LEFT ) / DSCRT_IDX_NUM_BUILT_IN_BTNS ][ ( pkt_hdr.id - SERIAL_MSG_CFG_PAGE_0_LEFT ) % DSCRT_IDX_NUM_BUILT_IN_BTNS ][ 0 ], (char *)data_buf );

                    //if( pkt_hdr.id == SERIAL_MSG_CFG_PAGE_0_LEFT )
                    //    {
                    //    snprintf( str, sizeof( str ), "ram:%s pg:%d bn:%d", screen_config.labels[ 0 ][ 0 ], ( ( pkt_hdr.id - SERIAL_MSG_CFG_PAGE_0_LEFT ) / DSCRT_IDX_NUM_BUILT_IN_BTNS ), ( ( pkt_hdr.id - SERIAL_MSG_CFG_PAGE_0_LEFT ) % DSCRT_IDX_NUM_BUILT_IN_BTNS ) );
                    //    screen_show_msg( str );
                    //    }

                    /*------------------------------------------------
                    Reset control variables
                    ------------------------------------------------*/
                    data_buf_idx = 0;
                    hdr_idx = 0;
                    }
                break;

            /*--------------------------------------------------------
            Process end config message
            --------------------------------------------------------*/
            case SERIAL_MSG_CFG_END:
                /*----------------------------------------------------
                Buffer incoming data
                ----------------------------------------------------*/
                data_buf[ data_buf_idx ] = incomingByte;
                data_buf_idx++;

                /*----------------------------------------------------
                If the size is reached process image and reset the
                serial processing
                ----------------------------------------------------*/
                if( data_buf_idx == pkt_hdr.size )
                    {
                    /*------------------------------------------------
                    get the number of images from the end message
                    ------------------------------------------------*/
                    memcpy( &num_images, data_buf, sizeof( num_images ) );

                    /*------------------------------------------------
                    store the number of images in the config
                    ------------------------------------------------*/
                    screen_config.num_screens = num_images;

                    /*------------------------------------------------
                    write config to nonvol
                    ------------------------------------------------*/
                    nonvol_write_config( &screen_config );

                    /*------------------------------------------------
                    Reset control variables
                    ------------------------------------------------*/
                    data_buf_idx = 0;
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
if( prev_img_buf_idx != data_buf_idx && !load_done )
    {
    sprintf( str, "%d", data_buf_idx );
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
