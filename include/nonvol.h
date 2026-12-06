/*********************************************************************
 *
 * NAME: nonvol.h
 *
 * DSCP: Nonvol declarations
 *
*********************************************************************/

#ifndef NONVOL_H
#define NONVOL_H

/*********************************************************************
 * INCLUDES
*********************************************************************/
#include "Arduino.h"
#include "img.h"
#include "screen.h"

/*********************************************************************
 * CONSTANTS
*********************************************************************/
#define WRITE_ENABLED ( true )       /* used for debugging           */

typedef uint32_t nonvol_addr_t32;    /* address of iamges in nonvol  */
enum
    {
    NONVOL_IMAGE_ADDR_0 = ( PICO_FLASH_SIZE_BYTES - ( IMAGE_ERASE_SIZE * ( IMAGE_IDX_0 + 1 ) ) ),
                                    /* nonvol address of image 0    */
    NONVOL_IMAGE_ADDR_1 = ( PICO_FLASH_SIZE_BYTES - ( IMAGE_ERASE_SIZE * ( IMAGE_IDX_1 + 1 ) ) ),
                                    /* nonvol address of image 1    */
    NONVOL_IMAGE_ADDR_2 = ( PICO_FLASH_SIZE_BYTES - ( IMAGE_ERASE_SIZE * ( IMAGE_IDX_2 + 1 ) ) ),
                                    /* nonvol address of image 2    */
    NONVOL_IMAGE_ADDR_3 = ( PICO_FLASH_SIZE_BYTES - ( IMAGE_ERASE_SIZE * ( IMAGE_IDX_3 + 1 ) ) )
                                    /* nonvol address of image 3    */
    };

#define NONVOL_CONFIG_NUM_SECTORS \
                        ( 1 )       /* size of config in sectors    */

#define NONVOL_CONFIG_ADDR \
                        ( NONVOL_IMAGE_ADDR_3 - ( NONVOL_CONFIG_NUM_SECTORS * FLASH_SECTOR_SIZE ) )
                                    /* address of nonvol config     */

/*********************************************************************
 * TYPES
*********************************************************************/

/*********************************************************************
 * PROTOTYPES
*********************************************************************/
uint8_t * nonvol_get_image_ptr
    (
    images_index_t8     img_idx
    );

char * nonvol_get_label_ptr
    (
    images_index_t8     img_idx,
    discrete_idx_t8     dscrt_idx
    );

uint32_t nonvol_get_num_pages
    (
    void
    );

void nonvol_write_image
    (
    images_index_t8     img_idx,
    uint8_t           * ptr,
    uint32_t            size
    );

void nonvol_write_config
    (
    screen_button_labels_type
                      * config_ptr
    );

#endif /* NONVOL_H */
