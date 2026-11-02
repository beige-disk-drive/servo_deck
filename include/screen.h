/*********************************************************************
 *
 * NAME: screen.h
 *
 * DSCP: Screen declarations
 *
*********************************************************************/

#ifndef SCREEN_H
#define SCREEN_H

/*********************************************************************
 * INCLUDES
*********************************************************************/
#include "Arduino.h"
#include "dscrt.h"

/*********************************************************************
 * CONSTANTS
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

typedef uint8_t page_change_dir_t8;
enum
    {
    PAGE_UP,
    PAGE_DOWN
    };

typedef struct                      /* button labels for all screens*/
    {
    uint32_t            num_screens;/* number of configured screens */
    char                labels[ IMAGE_NUM_IMAGES ][ DSCRT_IDX_NUM_BUILT_IN_BTNS ][ MAX_BUTTON_STRING_LEN ];
                                    /* labels for buttons           */
    } screen_button_labels_type;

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

void screen_chagne_page
    (
    page_change_dir_t8  page_dir    /* page up or down               */
    );

images_index_t8 screen_get_actv_page
    (
    void
    );

#endif /* SCREEN_H */
