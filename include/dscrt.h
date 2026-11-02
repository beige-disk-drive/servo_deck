/*********************************************************************
 *
 * NAME: dscrt.h
 *
 * DSCP: Discrete definitions
 *
*********************************************************************/

#ifndef DSCRT_H
#define DSCRT_H

/*********************************************************************
 * TYPES
*********************************************************************/
typedef uint8_t discrete_idx_t8;
enum
    {
    DSCRT_IDX_BTN_LEFT,
    DSCRT_IDX_BTN_CENTER,
    DSCRT_IDX_BTN_RIGHT,
    DSCRT_IDX_NUM_BUILT_IN_BTNS,
    DSCRT_IDX_BTN_1 = DSCRT_IDX_NUM_BUILT_IN_BTNS,
    DSCRT_IDX_BTN_2,
    DSCRT_IDX_BTN_3,
    DSCRT_IDX_BTN_4,
    DSCRT_IDX_BTN_5,
    DSCRT_IDX_BTN_6,
    DSCRT_NUM_DSCRTS
    };

typedef struct
    {
    bool                state;      /* discrete state       */
    bool                rise_edge;  /* rising edge detected */
    bool                fall_edge;  /* falling edge dectect */
    bool                long_press; /* long press detected  */
    bool                long_press_processed;
                                    /* long press read      */
    unsigned long       chng_time;  /* last change time     */
    } dscrt_cb_type;

/*********************************************************************
 * PROTOTYPES
*********************************************************************/
bool dscrt_get_latch_state
    (
    discrete_idx_t8     dscrt_idx   /* index of discrete to check   */
    );

bool dscrt_get_long_press_state
    (
    discrete_idx_t8     dscrt_idx   /* index of discrete to check   */
    );

void dscrt_init
    (
    void
    );

void dscrt_updt
    (
    void
    );

#endif /* DSCRT_H */
