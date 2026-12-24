// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef __BACKEND_ZACC_H__
#define __BACKEND_ZACC_H__

#include <linux/types.h>
#include "zcomp.h"

/*
 * ZACC hook operations - registered by rtk_zacc driver at init time.
 * This allows the zram zacc backend to call into the hardware driver
 * through function pointers instead of direct extern references.
 */
struct rtk_zacc_hooks {
	ssize_t (*encode)(void *dst, void const *src);
	ssize_t (*decode)(void *dst, void const *src, size_t size, int flag);
};

/* Hook registration API - called by rtk_zacc driver */
int zacc_register_hooks(struct rtk_zacc_hooks *hooks);
bool zacc_hooks_available(void);

extern const struct zcomp_ops backend_zacc;

#endif /* __BACKEND_ZACC_H__ */
