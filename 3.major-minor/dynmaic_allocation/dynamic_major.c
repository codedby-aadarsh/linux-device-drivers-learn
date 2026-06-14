#include <linux/kernel.h> 
#include <linux/module.h>  
#include <linux/init.h> 
#include <linux/fs.h> 

dev_t dev;

/*
this code does the dynamice alloction of the major and minor 
number 
*/
static int __init pass_argc_init(void)
{   
    alloc_chrdev_region(&dev,0,1,"ldd-devdynamic");
    printk(KERN_INFO "Major:%d and Minor:%d\n",MAJOR(dev),MINOR(dev));
    printk(KERN_INFO "Kernel Module Inserted Successfully...\n");
    return 0; /* Crucial return value for kernel execution stability */
}

/*
this is the module exit function
*/
static void __exit pass_argc_exit(void)
{   unregister_chrdev_region(dev,1);
    printk(KERN_INFO "Kernel Module Removed Successfully...\n");
}

module_init(pass_argc_init);
module_exit(pass_argc_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Aadarsh Mandal <aadarshmandal9354@gmail.com>");
MODULE_DESCRIPTION("A simple module allowing the passing of arguments");
MODULE_VERSION("0:1.0");
