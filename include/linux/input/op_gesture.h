/* SPDX-License-Identifier: GPL-2.0 */
/* OnePlus style screen-off gesture interface (/proc/touchpanel) */
#ifndef _LINUX_INPUT_OP_GESTURE_H
#define _LINUX_INPUT_OP_GESTURE_H

#include <linux/input.h>
#include <linux/types.h>

/* gesture IDs read back from /proc/touchpanel/coordinate */
#define OP_GESTURE_V	2
#define OP_GESTURE_NEXT	4	/* ">" */
#define OP_GESTURE_PREV	5	/* "<" */
#define OP_GESTURE_O	6
#define OP_GESTURE_PAUSE	7	/* "||" */
#define OP_GESTURE_M	12
#define OP_GESTURE_W	13
#define OP_GESTURE_S	14

/* returns 0 if the panel accepted the new state */
typedef int (*op_gesture_enable_t)(bool enable);

void op_gesture_init(op_gesture_enable_t enable_cb);
void op_gesture_report(struct input_dev *dev, int gesture);
bool op_gesture_double_tap_allowed(void);

#endif
