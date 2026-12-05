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
 * CONSTANTS
*********************************************************************/
#define WRITE_ENABLED ( true )      /* used for debugging           */
#define IMAGE_SIZE_IN_SECTORS \
                        ( 29 )      /* number of sectors an image   */
                                    /* takes up                     */
#define IMAGE_ERASE_SIZE \
                        ( IMAGE_SIZE_IN_SECTORS * FLASH_SECTOR_SIZE )
                                    /* size to erase for iamge      */
#define MAX_IMAGE_SIZE  ( IMAGE_ERASE_SIZE )
                                    /* max size is the same as the  */
                                    /* erase size                   */
#define MAX_BUTTON_STRING_LEN \
                        ( 15 )      /* max length of a button string*/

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

/*********************************************************************
 * PROTOTYPES
*********************************************************************/


#endif /* IMG_H */
