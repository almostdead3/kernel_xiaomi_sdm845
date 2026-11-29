// SPDX-License-Identifier: GPL-2.0
/*
 * OnePlus style screen-off gesture interface, based on the proc ABI of
 * OnePlus synaptics_driver_s3320.c. Gesture recognition itself is done by
 * the touch controller firmware.
 */
#include <linux/bitops.h>
#include <linux/fs.h>
#include <linux/input/op_gesture.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>

/* byte 0 of gesture_enable is bits 0-7, byte 1 is bits 8-15 */
#define OP_BIT_V		BIT(0)
#define OP_BIT_PAUSE		BIT(1)
#define OP_BIT_NEXT		BIT(3)
#define OP_BIT_PREV		BIT(4)
#define OP_BIT_O		BIT(6)
#define OP_BIT_DOUBLE_TAP	BIT(7)
#define OP_BIT_S		BIT(8)
#define OP_BIT_M		BIT(9)
#define OP_BIT_W		BIT(10)
#define OP_BIT_SINGLE_TAP	BIT(11)
#define OP_BIT_ENABLE		BIT(15)

/* only gestures that can actually be reported keep the panel awake */
#define OP_MUSIC	(OP_BIT_PAUSE | OP_BIT_NEXT | OP_BIT_PREV)
#define OP_LETTERS	(OP_BIT_V | OP_BIT_O | OP_BIT_S | OP_BIT_M | \
			 OP_BIT_W | OP_MUSIC)
#define OP_SUPPORTED	(OP_LETTERS | OP_BIT_DOUBLE_TAP | OP_BIT_ENABLE)

static op_gesture_enable_t op_enable_cb;
static unsigned int op_mask;
static int op_last_gesture;

static unsigned int op_gesture_bit(int gesture)
{
	switch (gesture) {
	case OP_GESTURE_V:
		return OP_BIT_V;
	case OP_GESTURE_O:
		return OP_BIT_O;
	case OP_GESTURE_M:
		return OP_BIT_M;
	case OP_GESTURE_W:
		return OP_BIT_W;
	case OP_GESTURE_S:
		return OP_BIT_S;
	case OP_GESTURE_PAUSE:
		return OP_BIT_PAUSE;
	case OP_GESTURE_NEXT:
		return OP_BIT_NEXT;
	case OP_GESTURE_PREV:
		return OP_BIT_PREV;
	default:
		return 0;
	}
}

void op_gesture_report(struct input_dev *dev, int gesture)
{
	if (!(op_mask & op_gesture_bit(gesture)))
		return;

	op_last_gesture = gesture;
	input_report_key(dev, KEY_F4, 1);
	input_sync(dev);
	input_report_key(dev, KEY_F4, 0);
	input_sync(dev);
}

/*
 * Block double tap only when this interface enabled letters without it, so
 * the existing sysfs / input event switches keep working.
 */
bool op_gesture_double_tap_allowed(void)
{
	return (op_mask & OP_BIT_DOUBLE_TAP) || !(op_mask & OP_LETTERS);
}

static ssize_t op_enable_read(struct file *file, char __user *ubuf,
			      size_t count, loff_t *ppos)
{
	char page[8];
	int len;

	len = scnprintf(page, sizeof(page), "%d\n",
			!!(op_mask & OP_SUPPORTED));
	return simple_read_from_buffer(ubuf, count, ppos, page, len);
}

/* userspace writes up to two raw bytes, plus an optional third */
static ssize_t op_enable_write(struct file *file, const char __user *ubuf,
			       size_t count, loff_t *ppos)
{
	u8 buf[3] = { 0 };
	unsigned int mask;

	if (!count || count > sizeof(buf))
		return count;
	if (copy_from_user(buf, ubuf, count))
		return -EFAULT;

	mask = buf[0] | (buf[1] << 8);
	if (op_enable_cb && !op_enable_cb(!!(mask & OP_SUPPORTED)))
		op_mask = mask;

	return count;
}

static const struct file_operations op_enable_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = op_enable_read,
	.write = op_enable_write,
};

/* firmware gives no stroke points here, so they are reported as zero */
static ssize_t op_coordinate_read(struct file *file, char __user *ubuf,
				  size_t count, loff_t *ppos)
{
	char page[48];
	int len;

	len = scnprintf(page, sizeof(page),
			"%d,0:0,0:0,0:0,0:0,0:0,0:0,0\n", op_last_gesture);
	return simple_read_from_buffer(ubuf, count, ppos, page, len);
}

static const struct file_operations op_coordinate_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = op_coordinate_read,
};

void op_gesture_init(op_gesture_enable_t enable_cb)
{
	struct proc_dir_entry *dir;

	if (op_enable_cb)
		return;

	dir = proc_mkdir("touchpanel", NULL);
	if (!dir) {
		pr_err("op_gesture: cannot create /proc/touchpanel\n");
		return;
	}
	op_enable_cb = enable_cb;

	if (!proc_create("gesture_enable", 0666, dir, &op_enable_fops) ||
	    !proc_create("coordinate", 0444, dir, &op_coordinate_fops))
		pr_err("op_gesture: cannot create proc entries\n");
}
