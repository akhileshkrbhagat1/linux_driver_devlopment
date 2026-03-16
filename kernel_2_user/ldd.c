#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Akhilesh");
MODULE_DESCRIPTION("Loadable kernel module!");

static struct proc_dir_entry *costom_proc_node;

static ssize_t kr_read(struct file * file_pointer, char *user_space_buffer, size_t count, loff_t * offset ){

    char msg[] = "Ack!\n";
    size_t len = strlen(msg);
    int result;
    if (*offset >= len){
        return 0;
    }

    result = copy_to_user (user_space_buffer, msg, len);

    printk("kr_read\n");
    *offset += len;
    return len;
}

struct proc_ops driver_proc_ops ={
    .proc_read = kr_read
};


static int kr_module_init(void)
{
    printk ("Kr_init_module: entry \n");
    
    costom_proc_node = proc_create("Kr_driver", 0, NULL, &driver_proc_ops);

    printk ("Kr_init_module: exit \n");
    return 0;
}

static void kr_module_exit(void)
{
    printk("kr_module exit: entry \n");

    proc_remove(costom_proc_node);
    printk("kr_module exit: exit \n");
}

module_init(kr_module_init);
module_exit(kr_module_exit);