/* SPDX-License-Identifier: LGPL-2.1-or-later */
#pragma once

#include <sys/types.h>
#include <unistd.h>

/* Linux exposes separate filesystem UIDs/GIDs; BSD does not. Approximate them with the effective IDs. */
static inline uid_t setfsuid(uid_t uid) {
        (void) uid;
        return geteuid();
}

static inline gid_t setfsgid(gid_t gid) {
        (void) gid;
        return getegid();
}
