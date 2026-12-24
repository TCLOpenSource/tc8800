// SPDX-License-Identifier: GPL-2.0
//
#include <linux/math64.h>
#include <linux/types.h>

u64 __udivmoddi4(u64 numerator, u64 denominator, u64 *remainder)
{
    return div64_u64_rem(numerator, denominator, remainder);
}
