/*********************************************************************
 *
 * NAME: screen.cpp
 *
 * DSCP: Screen manager
 *
*********************************************************************/

/*********************************************************************
 * INCLUDES
*********************************************************************/
#include "Arduino.h"
#include "img.h"
#include "screen.h"
#include <PNGdec.h>
#include <TFT_eSPI.h>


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
 * NAME: screen_init
 *
 * FUNC: Power up screen module
 *
*********************************************************************/

void screen_init
    (
    void
    )
{
/*--------------------------------------------------------------------
Setup screen
--------------------------------------------------------------------*/
tft.begin();
tft.fillScreen(TFT_BLACK);

/*--------------------------------------------------------------------
Show initial screen
--------------------------------------------------------------------*/
screen_draw_screen( IMAGE_IDX_0 );

}   /* screen_init() */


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
/*--------------------------------------------------------------------
Store current text color
--------------------------------------------------------------------*/
uint16_t current_color = tft.textcolor;

/*--------------------------------------------------------------------
Set text to red with black background
--------------------------------------------------------------------*/
tft.setTextColor( TFT_RED, TFT_BLACK );

/*--------------------------------------------------------------------
Print text to the middle of the screen
--------------------------------------------------------------------*/
tft.drawCentreString( msg, ( SCREEN_WIDTH / 2 ), ( SCREEN_WIDTH / 2 ), 2 );

/*--------------------------------------------------------------------
Restore old text color
--------------------------------------------------------------------*/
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
/*--------------------------------------------------------------------
Setup image
--------------------------------------------------------------------*/
int16_t rc = png.openFLASH( ptr, MAX_IMAGE_SIZE, pngDraw );

/*--------------------------------------------------------------------
Display image
--------------------------------------------------------------------*/
if ( rc == PNG_SUCCESS )
    {
    tft.startWrite();
    rc = png.decode( NULL, 0 );
    tft.endWrite();
    // png.close(); // not needed for memory->memory decode
    }

}   /* screen_show_image() */


/*********************************************************************
 *
 * NAME: screen_draw_screen
 *
 * FUNC: Show main screen with image and footer
 *
*********************************************************************/
void screen_draw_screen
    (
    images_index_t8     img_idx
    )
{
/*--------------------------------------------------------------------
Error check input
--------------------------------------------------------------------*/
if( img_idx >= IMAGE_NUM_IMAGES )
    {
    return;
    }

/*--------------------------------------------------------------------
Show default image
--------------------------------------------------------------------*/
screen_show_image( nonvol_get_image_ptr( img_idx ) );

/*--------------------------------------------------------------------
Black out the bottom of the screen
--------------------------------------------------------------------*/
tft.fillRect( X_ORIGIN, ( SCREEN_HEIGHT - BOTTOM_BOX_HEIGHT ), SCREEN_WIDTH, BOTTOM_BOX_HEIGHT, TFT_BLACK );

/*--------------------------------------------------------------------
Add button texts
--------------------------------------------------------------------*/
tft.drawString(       "VS Code", ( LINE_1_X_PAD ),                ( ( SCREEN_HEIGHT - BOTTOM_BOX_HEIGHT ) + ( BOTTOM_BOX_HEIGHT / 8 ) ), 2 );
tft.drawRightString(  "Git",     ( SCREEN_WIDTH - LINE_1_X_PAD ), ( ( SCREEN_HEIGHT - BOTTOM_BOX_HEIGHT ) + ( BOTTOM_BOX_HEIGHT / 8 ) ), 2 );
tft.drawCentreString( "Build",   ( SCREEN_WIDTH / 2 ),            ( ( SCREEN_HEIGHT - BOTTOM_BOX_HEIGHT ) + ( BOTTOM_BOX_HEIGHT / 2 ) ), 2 );

}   /* screen_draw_screen() */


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
/*--------------------------------------------------------------------
Local variables
--------------------------------------------------------------------*/
uint16_t lineBuffer[ SCREEN_WIDTH ];

/*--------------------------------------------------------------------
Process image
--------------------------------------------------------------------*/
png.getLineAsRGB565( pDraw, lineBuffer, PNG_RGB565_BIG_ENDIAN, 0xffffffff );
tft.pushImage( xpos, ypos + pDraw->y, pDraw->iWidth, 1, lineBuffer );

/*--------------------------------------------------------------------
Return success
--------------------------------------------------------------------*/
return( 1 );

}   /* pngDraw() */
