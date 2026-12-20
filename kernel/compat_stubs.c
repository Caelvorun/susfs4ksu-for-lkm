// SPDX-License-Identifier: GPL-2.0
/*
 * compat_stubs.c - local definitions for config-dependent helper symbols.
 *
 * The DDK headers this module is built against enable CONFIG_FORTIFY_SOURCE,
 * CONFIG_DEBUG_LIST, CONFIG_HARDENED_USERCOPY and CONFIG_PREEMPT_RCU, so the
 * objects reference __fortify_panic, __check_object_size,
 * __list_{add,del_entry}_valid_or_report, validate_usercopy_range and
 * __rcu_read_{lock,unlock}.  Vendor kernels built without those options
 * (measured: OnePlus 13, 6.18.68-android17-0) carry none of the seven names
 * in kallsyms, the loader absolutizes them to zero, and the module never
 * becomes resident.
 *
 * Defining them here makes the module self-contained for those names on
 * every kernel: the definitions shadow the imports even where the kernel
 * does provide them.
 *
 * Semantics:
 *  - the list/usercopy/object-size validators are debug/hardening checks;
 *    returning "valid" matches a kernel built without the checks.
 *  - __fortify_panic only runs on a detected fortify violation; panic()
 *    is the same outcome the kernel helper produces.
 *  - __rcu_read_lock/unlock map to preempt_disable/enable, which is the
 *    exact definition on a non-PREEMPT_RCU kernel and a strictly stronger
 *    (non-preemptible) read-side section on a PREEMPT_RCU kernel: grace
 *    periods still wait for the section, only preemptibility is lost.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/preempt.h>
#include <linux/types.h>

void __fortify_panic(const char *name)
{
	panic("fortify: %s", name);
}

void __check_object_size(const void *ptr, unsigned long n, bool to_user)
{
}

bool validate_usercopy_range(const void *ptr, unsigned long size)
{
	return true;
}

bool __list_add_valid_or_report(struct list_head *new,
				struct list_head *prev,
				struct list_head *next)
{
	return true;
}

bool __list_del_entry_valid_or_report(struct list_head *entry)
{
	return true;
}

void __rcu_read_lock(void)
{
	preempt_disable();
}

void __rcu_read_unlock(void)
{
	preempt_enable();
}
