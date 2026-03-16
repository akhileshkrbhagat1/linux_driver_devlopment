#include <linux/init.h>
#include <linux/module.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Akhilesh");
MODULE_DESCRIPTION("First Kernel Module");

static int kr_module_init(void)
{
    printk(KERN_INFO "Hello, World! from Kernel (Hi from Kr_akhilesh)\n");
    return 0;
}

static void kr_module_exit(void)
{
    printk(KERN_INFO "Bye!!!\n");
}

module_init(kr_module_init);
module_exit(kr_module_exit);