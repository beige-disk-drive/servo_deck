/*********************************************************************
 *
 * NAME: screen.h
 *
 * DSCP: Screen declarations
 *
*********************************************************************/

/*********************************************************************
 * INCLUDES
*********************************************************************/
#include "Arduino.h"

/*********************************************************************
 * CONSTANTSS
*********************************************************************/
#define SCREEN_WIDTH    ( 240 )     /* screen width                 */
#define SCREEN_HEIGHT   ( 240 )     /* screen height                */
#define BOTTOM_BOX_HEIGHT \
                        ( 60 )      /* size of box at screen bottom */
#define LINE_1_X_PAD    ( 40 )      /* Top row of text at the bottom*/
                                    /* of the screen pad from the   */
                                    /* edge in x direction          */
#define X_ORIGIN        ( 0 )       /* X starting value             */

/*********************************************************************
 * TYPES
*********************************************************************/

/*********************************************************************
 * PROTOTYPES
*********************************************************************/

void screen_init
    (
    void
    );

void screen_show_msg
    (
    char              * msg
    );

void screen_show_image
    (
    uint8_t           * ptr         /* pointer to image to show     */
    );

void screen_draw_screen
    (
    images_index_t8     img_idx
    );
