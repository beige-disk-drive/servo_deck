/*********************************************************************
 *
 * NAME: main.cpp
 *
 * DSCP: Main program setup and loop
 *
*********************************************************************/

/*********************************************************************
 * INCLUDES
*********************************************************************/
#include "Arduino.h"
#include <PNGdec.h>
#include "img.h"
#include "SPI.h"
#include <TFT_eSPI.h>
#include "screen.h"
#include "serial.h"

/*********************************************************************
 * CONSTANTSS
*********************************************************************/


/*********************************************************************
 * VARIABLES
*********************************************************************/
PNG                     png;        /* PNG decoder instance         */
int16_t                 xpos = 0;   /* x position                   */
int16_t                 ypos = 0;   /* y position                   */
TFT_eSPI                tft = TFT_eSPI();
                                    /* library object               */

/*********************************************************************
 * PROTOTYPES
*********************************************************************/
int pngDraw(PNGDRAW *pDraw);

/*********************************************************************
 * FUNCTIONS
*********************************************************************/


/*********************************************************************
 *
 * NAME: setup
 *
 * FUNC: System setup
 *
*********************************************************************/

void setup
    (
    void
    )
{
serial_init();

// Initialise the TFT
tft.begin();
tft.fillScreen(TFT_BLACK);


uint32_t image_flash_addr = XIP_BASE + IMAGE_NONVOL_ADDR_0;

int16_t rc = png.openFLASH( nonvol_get_image_ptr( IMAGE_IDX_0 ), MAX_IMAGE_SIZE, pngDraw );
if( rc == PNG_SUCCESS )
    {
    tft.startWrite();
    rc = png.decode( NULL, 0 );
    tft.endWrite();
    // png.close(); // not needed for memory->memory decode
    }

// Block out bottom of the screen
tft.fillRect( X_ORIGIN, ( SCREEN_HEIGHT - BOTTOM_BOX_HEIGHT ), SCREEN_WIDTH, BOTTOM_BOX_HEIGHT, TFT_BLACK );

// Add text
tft.drawString(       "VS Code", ( LINE_1_X_PAD ),                ( ( SCREEN_HEIGHT - BOTTOM_BOX_HEIGHT ) + ( BOTTOM_BOX_HEIGHT / 8 ) ), 2 );
tft.drawRightString(  "Git",     ( SCREEN_WIDTH - LINE_1_X_PAD ), ( ( SCREEN_HEIGHT - BOTTOM_BOX_HEIGHT ) + ( BOTTOM_BOX_HEIGHT / 8 ) ), 2 );
tft.drawCentreString( "Build",   ( SCREEN_WIDTH / 2 ),            ( ( SCREEN_HEIGHT - BOTTOM_BOX_HEIGHT ) + ( BOTTOM_BOX_HEIGHT / 2 ) ), 2 );
}


/*********************************************************************
 *
 * NAME: loop
 *
 * FUNC: Main program loop
 *
*********************************************************************/

void loop()
{
uint32_t prev_img_buf_idx;
char str[ 10 ];
char pkt_hdr;
bool pkt_hdr_read = false;
bool load_done = false;

serial_prdc();

# if 0
char str_buf[ 100 ];
uint32_t image_flash_addr = XIP_BASE + IMAGE_NONVOL_ADDR_0;




prev_img_buf_idx = img_buf_idx;

  while (Serial.available() > 0)
    {
    bool single_byte = ( Serial.available() == 1 );

    char incomingByte = Serial.read(); // Read the oldest byte

    if( single_byte && ( incomingByte == 0xA0 ) )
        {
        load_done = true;
        tft.drawCentreString( "load done",   ( SCREEN_WIDTH / 2 ),            ( ( SCREEN_HEIGHT - BOTTOM_BOX_HEIGHT ) + ( BOTTOM_BOX_HEIGHT / 2 ) ), 2 );
        }


    img_buf[ img_buf_idx ] = incomingByte;
    img_buf_idx++;
    last_pkt_time = millis();
    }

if( prev_img_buf_idx != img_buf_idx )
    {
    sprintf( str, "%d", img_buf_idx );
    tft.drawCentreString( str,   ( SCREEN_WIDTH / 2 ),            ( ( SCREEN_HEIGHT - BOTTOM_BOX_HEIGHT ) + ( BOTTOM_BOX_HEIGHT / 2 ) ), 2 );
    }

if( load_done )
    {
    //tft.drawCentreString( "Complete",   ( SCREEN_WIDTH / 2 ),            ( ( SCREEN_HEIGHT - BOTTOM_BOX_HEIGHT ) + ( BOTTOM_BOX_HEIGHT / 2 ) ), 2 );


    nonvol_write_image( IMAGE_IDX_0, img_buf, img_buf_idx );




    int16_t rc = png.openFLASH((uint8_t *)nonvol_get_image_ptr( IMAGE_IDX_0 ), MAX_IMAGE_SIZE, pngDraw);
    if (rc == PNG_SUCCESS) {
        tft.startWrite();
        rc = png.decode(NULL, 0);
        tft.endWrite();
        // png.close(); // not needed for memory->memory decode
    }


    img_buf_idx = 0;
    }
#endif
}


/*********************************************************************
 *
 * NAME: pngDraw
 *
 * FUNC: Render image on the TFT
 *
*********************************************************************/
int pngDraw
    (
    PNGDRAW             *pDraw
    )
{
uint16_t lineBuffer[ SCREEN_WIDTH ];
png.getLineAsRGB565( pDraw, lineBuffer, PNG_RGB565_BIG_ENDIAN, 0xffffffff );
tft.pushImage( xpos, ypos + pDraw->y, pDraw->iWidth, 1, lineBuffer );

return( 1 );
}


/*********************************************************************
 *
 * NAME: screen_show_msg
 *
 * FUNC: Show a message on the screen
 *
*********************************************************************/

void screen_show_msg
    (
    char              * msg
    )
{
uint16_t current_color = tft.textcolor;
tft.setTextColor( TFT_RED, TFT_BLACK );
tft.drawCentreString( msg, ( SCREEN_WIDTH / 2 ), ( SCREEN_WIDTH / 2 ), 2 );
tft.setTextColor( current_color );

}   /* screen_show_msg() */


/*********************************************************************
 *
 * NAME: screen_show_image
 *
 * FUNC: Show an image on the screen
 *
*********************************************************************/

void screen_show_image
    (
    uint8_t           * ptr         /* pointer to image to show     */
    )
{
int16_t rc = png.openFLASH( ptr, MAX_IMAGE_SIZE, pngDraw );
if ( rc == PNG_SUCCESS )
    {
    tft.startWrite();
    rc = png.decode( NULL, 0 );
    tft.endWrite();
    // png.close(); // not needed for memory->memory decode
    }

}   /* screen_show_image() */
