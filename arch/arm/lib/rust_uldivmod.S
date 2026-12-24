/* SPDX-License-Identifier: GPL-2.0 */

#include <linux/linkage.h>
#include <asm/assembler.h>

	.text
	.align	2

ENTRY(__aeabi_uldivmod)

	push	{r6, lr}
	sub	sp, sp, #16

	add	r6, sp, #8
	str	r6, [sp]

	bl	__udivmoddi4

	ldr	r2, [sp, #8]
	ldr	r3, [sp, #12]

	add	sp, sp, #16
	pop	{r6, pc}

ENDPROC(__aeabi_uldivmod)
