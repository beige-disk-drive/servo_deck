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

/*********************************************************************
 * CONSTANTSS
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
    uint8_t             screen_idx, /* screen page number           */
    uint8_t             button_idx  /* button index                 */
    );
