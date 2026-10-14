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

/*********************************************************************
 * CONSTANTSS
*********************************************************************/
const uint32_t image_nonvol_addr_by_idx[] = \
{
    IMAGE_NONVOL_ADDR_0,
    IMAGE_NONVOL_ADDR_1,
    IMAGE_NONVOL_ADDR_2,
    IMAGE_NONVOL_ADDR_3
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
 && ( size < MAX_IMAGE_SIZE ) )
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
    }
#endif

}   /* nonvol_write_image() */
