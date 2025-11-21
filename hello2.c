// SPDX-License-Identifier: Dual BSD/GPL
#include <linux/module.h>
#include <linux/init.h>
#include <linux/moduleparam.h>
#include <linux/errno.h>
#include "hello1.h"

MODULE_AUTHOR("Fariga Olexiy <fariga.olexiy@lll.kpi.ua>");
MODULE_DESCRIPTION("hello2 module. This module uses print_hello() function exported in hello1");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int howmany = 1;
module_param(howmany, uint, 0644);
MODULE_PARM_DESC(howmany, "Number of times to print 'Hello, world!' message");

static int __init hello2_init(void)
{
	unsigned int i;

	if (howmany == 0 || (howmany >= 5 && howmany <= 10))
		pr_warn("hello2: parameter howmany=%u is unusual\n", howmany);

	if (howmany > 10) {
		pr_err("hello2: parameter howmany=%u is too large, aborting\n", howmany);
		return -EINVAL;
	}

	for (i = 0; i < howmany; i++)
		print_hello();

	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
