/*********************************************************************
 *
 * NAME: img.h
 *
 * DSCP: Image processing declarations
 *
*********************************************************************/

#ifndef IMG_H
#define IMG_H

// Image files can be converted to arrays using the tool here:
// https://notisrac.github.io/FileToCArray/
// To use this tool:
//   1. Drag and drop file on "Browse..." button
//   2. Tick box "Treat as binary"
//   3. Click "Convert"
//   4. Click "Save as file" and move the header file to sketch folder
//   5. Open the sketch in IDE
//   6. Include the header file containing the array

/*********************************************************************
 * INCLUDES
*********************************************************************/
#include "Arduino.h"
#include <hardware/flash.h>

/*********************************************************************
 * CONSTANTSS
*********************************************************************/
#define WRITE_ENABLED ( false )     /* used for debugging           */
#define IMAGE_SIZE_IN_SECTORS \
                        ( 29 )      /* number of sectors an image   */
                                    /* takes up                     */
#define IMAGE_ERASE_SIZE \
                        ( IMAGE_SIZE_IN_SECTORS * FLASH_SECTOR_SIZE )
                                    /* size to erase for iamge      */
#define MAX_IMAGE_SIZE  ( IMAGE_ERASE_SIZE )
                                    /* max size is the same as the  */
                                    /* erase size                   */

/*********************************************************************
 * TYPES
*********************************************************************/
typedef uint8_t images_index_t8;    /* image file index             */
enum
    {
    IMAGE_IDX_0,
    IMAGE_IDX_1,
    IMAGE_IDX_2,
    IMAGE_IDX_3,
    IMAGE_NUM_IMAGES
    };

typedef uint32_t image_nonvol_addr_t32;
enum                                /* address of iamges in nonvol  */
    {
    IMAGE_NONVOL_ADDR_0 = ( PICO_FLASH_SIZE_BYTES - ( IMAGE_ERASE_SIZE * ( IMAGE_IDX_0 + 1 ) ) ),
                                    /* nonvol address of image 0    */
    IMAGE_NONVOL_ADDR_1 = ( PICO_FLASH_SIZE_BYTES - ( IMAGE_ERASE_SIZE * ( IMAGE_IDX_1 + 1 ) ) ),
                                    /* nonvol address of image 1    */
    IMAGE_NONVOL_ADDR_2 = ( PICO_FLASH_SIZE_BYTES - ( IMAGE_ERASE_SIZE * ( IMAGE_IDX_2 + 1 ) ) ),
                                    /* nonvol address of image 2    */
    IMAGE_NONVOL_ADDR_3 = ( PICO_FLASH_SIZE_BYTES - ( IMAGE_ERASE_SIZE * ( IMAGE_IDX_3 + 1 ) ) )
                                    /* nonvol address of image 3    */
    };

/*********************************************************************
 * PROTOTYPES
*********************************************************************/
uint8_t * nonvol_get_image_ptr
    (
    images_index_t8     img_idx
    );

void nonvol_write_image
    (
    images_index_t8     img_idx,
    uint8_t           * ptr,
    uint32_t            size
    );

#endif /* IMG_H */
