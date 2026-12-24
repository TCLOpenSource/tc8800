// SPDX-License-Identifier: GPL-2.0-or-later

#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/lzo.h>
#include <linux/module.h>

#include "backend_zacc.h"

/*
 * ZACC hook function pointers — set by rtk_zacc driver at init time
 * via zacc_register_hooks(). Until registered, all operations return -ENODEV.
 */
static struct rtk_zacc_hooks *zacc_hooks;

/**
 * zacc_register_hooks() - Register ZACC encode/decode hook functions
 * @hooks: pointer to a static or kmalloc'd hooks struct
 *
 * Called by the rtk_zacc hardware driver during its module init.
 * Returns 0 on success, -EINVAL for NULL/incomplete hooks, -EBUSY if
 * already registered.
 */
int zacc_register_hooks(struct rtk_zacc_hooks *hooks)
{
	if (!hooks || !hooks->encode || !hooks->decode)
		return -EINVAL;

	if (zacc_hooks)
		return -EBUSY;

	zacc_hooks = hooks;
	pr_debug("zacc: hooks registered (encode=%ps, decode=%ps)\n",
		 hooks->encode, hooks->decode);
	return 0;
}
EXPORT_SYMBOL(zacc_register_hooks);

/**
 * zacc_hooks_available() - Check if ZACC hooks are registered
 *
 * Returns true if the hardware driver has registered its hooks.
 */
bool zacc_hooks_available(void)
{
	return zacc_hooks != NULL;
}
EXPORT_SYMBOL(zacc_hooks_available);

static void zacc_release_params(struct zcomp_params *params)
{
}

static int zacc_setup_params(struct zcomp_params *params)
{
	return 0;
}

static int zacc_create(struct zcomp_params *params, struct zcomp_ctx *ctx)
{
	/* ZACC is a hardware engine; no per-CPU workspace needed */
	ctx->context = NULL;
	return 0;
}

static void zacc_destroy(struct zcomp_ctx *ctx)
{
}

static int zacc_compress(struct zcomp_params *params, struct zcomp_ctx *ctx,
			 struct zcomp_req *req)
{
	ssize_t rv;

	if (unlikely(!zacc_hooks || !zacc_hooks->encode))
		return -ENODEV;

	rv = zacc_hooks->encode(req->dst, req->src);
	if (rv < 0)
		return (int)rv;

	req->dst_len = (size_t)rv;
	return 0;
}

static int zacc_decompress(struct zcomp_params *params, struct zcomp_ctx *ctx,
			   struct zcomp_req *req)
{
	ssize_t rv;

	if (unlikely(!zacc_hooks || !zacc_hooks->decode))
		return -ENODEV;

	rv = zacc_hooks->decode(req->dst, req->src, req->src_len, 1);
	if (rv < 0)
		return (int)rv;

	return 0;
}

const struct zcomp_ops backend_zacc = {
	.compress	= zacc_compress,
	.decompress	= zacc_decompress,
	.create_ctx	= zacc_create,
	.destroy_ctx	= zacc_destroy,
	.setup_params	= zacc_setup_params,
	.release_params	= zacc_release_params,
	.name		= "zacc",
};
EXPORT_SYMBOL(backend_zacc);
