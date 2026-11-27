/* SPDX-License-Identifier: LGPL-2.1-or-later */
#pragma once

/*
 * Linux <linux/msdos_fs.h> — MS-DOS/FAT filesystem definitions.
 * FreeBSD shim for compilation purposes only.
 */

#include <stdint.h>
#include <sys/ioctl.h>

#include <linux/magic.h>

/* FAT file attributes */
#define ATTR_RO         1       /* read-only */
#define ATTR_HIDDEN     2       /* hidden */
#define ATTR_SYS        4       /* system */
#define ATTR_VOLUME     8       /* volume label */
#define ATTR_DIR        16      /* directory */
#define ATTR_ARCH       32      /* archived */

#define FAT_IOCTL_GET_ATTRIBUTES        _IOR('r', 0x10, uint32_t)
#define FAT_IOCTL_SET_ATTRIBUTES        _IOW('r', 0x11, uint32_t)
#define FAT_IOCTL_GET_VOLUME_ID         _IOR('r', 0x13, uint32_t)
