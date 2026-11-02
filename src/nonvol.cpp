/*********************************************************************
 *
 * NAME: nonvol.cpp
 *
 * DSCP: Nonvolatile memory manager
 *
*********************************************************************/

/*********************************************************************
 * INCLUDES
*********************************************************************/
#include "Arduino.h"
#include "img.h"
#include <hardware/flash.h>
#include <hardware/sync.h>
#include "nonvol.h"
#include "screen.h"
#include "dscrt.h"

/*********************************************************************
 * CONSTANTS
*********************************************************************/
const uint32_t image_nonvol_addr_by_idx[] = \
    {
    NONVOL_IMAGE_ADDR_0,
    NONVOL_IMAGE_ADDR_1,
    NONVOL_IMAGE_ADDR_2,
    NONVOL_IMAGE_ADDR_3
    };

/*********************************************************************
 * FUNCTIONS
*********************************************************************/

/*********************************************************************
 *
 * NAME: nonvol_get_image_ptr
 *
 * FUNC: get the pointer to an image in memory mapped nonvol
 *
*********************************************************************/
uint8_t * nonvol_get_image_ptr
    (
    images_index_t8     img_idx
    )
{
/*--------------------------------------------------------------------
Check parameter
--------------------------------------------------------------------*/
if( img_idx < IMAGE_NUM_IMAGES )
    {
    /*----------------------------------------------------------------
    Calcualte address
    ----------------------------------------------------------------*/
    uint32_t addr = XIP_BASE + image_nonvol_addr_by_idx[ img_idx ];

    return( (uint8_t *)addr );
    }
else
    {
    return( NULL );
    }

}   /* nonvol_get_image_ptr() */


/*********************************************************************
 *
 * NAME: nonvol_get_label_ptr
 *
 * FUNC: get the pointer to an label in memory mapped nonvol
 *
*********************************************************************/
char * nonvol_get_label_ptr
    (
    images_index_t8     img_idx,
    discrete_idx_t8     dscrt_idx
    )
{
/*--------------------------------------------------------------------
Check parameter
--------------------------------------------------------------------*/
if( ( img_idx < IMAGE_NUM_IMAGES )
 && ( dscrt_idx < DSCRT_IDX_NUM_BUILT_IN_BTNS ) )
    {
    /*----------------------------------------------------------------
    Calcualte address
    ----------------------------------------------------------------*/
    uint32_t addr = XIP_BASE + NONVOL_CONFIG_ADDR;
    screen_button_labels_type * config_ptr = (screen_button_labels_type *)addr;

    return( (char *)config_ptr->labels[ img_idx ][ dscrt_idx ] );
    }
else
    {
    return( NULL );
    }

}   /* nonvol_get_label_ptr() */


/*********************************************************************
 *
 * NAME: nonvol_get_num_pages
 *
 * FUNC: get the number of pages from config
 *
*********************************************************************/
uint32_t nonvol_get_num_pages
    (
    void
    )
{
/*--------------------------------------------------------------------
Return the number of pages from the config
--------------------------------------------------------------------*/
uint32_t addr = XIP_BASE + NONVOL_CONFIG_ADDR;
screen_button_labels_type * config_ptr = (screen_button_labels_type *)addr;

return( config_ptr->num_screens );

}   /* nonvol_get_num_pages() */


/*********************************************************************
 *
 * NAME: nonvol_write_image
 *
 * FUNC: write an image to one of the reserved nonvol spots
 *
*********************************************************************/
void nonvol_write_image
    (
    images_index_t8     img_idx,
    uint8_t           * ptr,
    uint32_t            size
    )
{
#if WRITE_ENABLED
/*--------------------------------------------------------------------
Check parameters
--------------------------------------------------------------------*/
if( ( img_idx < IMAGE_NUM_IMAGES )
 && ( NULL != ptr )
 && ( size < MAX_IMAGE_SIZE )
 && ( 0 != memcmp( (void *)( XIP_BASE + image_nonvol_addr_by_idx[ img_idx ] ), (void *)ptr, size ) ) )
    {
    /*----------------------------------------------------------------
    Disable interrupts
    ----------------------------------------------------------------*/
    uint32_t ints = save_and_disable_interrupts();

    /*----------------------------------------------------------------
    Erase and write flash
    ----------------------------------------------------------------*/
    flash_range_erase( image_nonvol_addr_by_idx[ img_idx ], IMAGE_ERASE_SIZE );
    flash_range_program( image_nonvol_addr_by_idx[ img_idx ], ptr, size );

    /*----------------------------------------------------------------
    Enable interrupts
    ----------------------------------------------------------------*/
    restore_interrupts ( ints );

    screen_show_msg( "nonvol written" );
    }
#endif

}   /* nonvol_write_image() */


/*********************************************************************
 *
 * NAME: nonvol_write_config
 *
 * FUNC: write the config to the reserved nonvol spot
 *
*********************************************************************/
void nonvol_write_config
    (
    screen_button_labels_type
                      * config_ptr
    )
{
#if WRITE_ENABLED
/*--------------------------------------------------------------------
Check parameters
--------------------------------------------------------------------*/
if( ( NULL != config_ptr )
 && ( 0 != memcmp( (void *)( XIP_BASE + NONVOL_CONFIG_ADDR ), (void *)config_ptr, sizeof( screen_button_labels_type ) ) ) )
    {
    /*----------------------------------------------------------------
    Disable interrupts
    ----------------------------------------------------------------*/
    uint32_t ints = save_and_disable_interrupts();

    /*----------------------------------------------------------------
    Erase and write flash
    ----------------------------------------------------------------*/
    flash_range_erase( NONVOL_CONFIG_ADDR, ( NONVOL_CONFIG_NUM_SECTORS * FLASH_SECTOR_SIZE ) );
    flash_range_program( NONVOL_CONFIG_ADDR, (uint8_t *)config_ptr, sizeof( screen_button_labels_type ) );

    /*----------------------------------------------------------------
    Enable interrupts
    ----------------------------------------------------------------*/
    restore_interrupts ( ints );
    }
#endif

}   /* nonvol_write_config() */
