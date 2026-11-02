/*********************************************************************
 *
 * NAME: serial.h
 *
 * DSCP: Serial processing declarations
 *
*********************************************************************/

/*********************************************************************
 * INCLUDES
*********************************************************************/
#include "Arduino.h"
#include "dscrt.h"
#include "screen.h"

#ifndef SERIAL_H
#define SERIAL_H

/*********************************************************************
 * CONSTANTS
*********************************************************************/

/*********************************************************************
 * TYPES
*********************************************************************/
typedef uint32_t serial_msg_id_t32;
enum
    {
    SERIAL_MSG_ID_IMAGE_0,
    SERIAL_MSG_ID_IMAGE_1,
    SERIAL_MSG_ID_IMAGE_2,
    SERIAL_MSG_ID_IMAGE_3,
    SERIAL_MSG_BTN_PRESS,
    SERIAL_MSG_CFG_PAGE_0_LEFT,
    SERIAL_MSG_CFG_PAGE_0_CENTER,
    SERIAL_MSG_CFG_PAGE_0_RIGHT,
    SERIAL_MSG_CFG_PAGE_1_LEFT,
    SERIAL_MSG_CFG_PAGE_1_CENTER,
    SERIAL_MSG_CFG_PAGE_1_RIGHT,
    SERIAL_MSG_CFG_PAGE_2_LEFT,
    SERIAL_MSG_CFG_PAGE_2_CENTER,
    SERIAL_MSG_CFG_PAGE_2_RIGHT,
    SERIAL_MSG_CFG_PAGE_3_LEFT,
    SERIAL_MSG_CFG_PAGE_3_CENTER,
    SERIAL_MSG_CFG_PAGE_3_RIGHT,
    SERIAL_MSG_CFG_END,
    SERIAL_MSG_ID_NUM_MSGS
    };

typedef struct
    {
    serial_msg_id_t32   id;         /* message ID                   */
    uint32_t            size;       /* message size                 */
    } serial_msg_hdr_t;

typedef struct
    {
    serial_msg_hdr_t    hdr;        /* message header               */
    uint8_t             screen;     /* screen ID                    */
    uint8_t             button;     /* button ID                    */
    uint16_t            pad;        /* strcture pad                 */
    } serial_btn_press_msg;

/*********************************************************************
 * PROTOTYPES
*********************************************************************/
void serial_init
    (
    void
    );

void serial_prdc
    (
    void
    );

void serial_send_but_press
    (
    images_index_t8     screen_idx, /* screen page number           */
    discrete_idx_t8     button_idx  /* button index                 */
    );

#endif /* SERIAL_H */
