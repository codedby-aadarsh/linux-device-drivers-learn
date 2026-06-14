#include <linux/kernel.h> 
#include <linux/module.h>  
#include <linux/init.h> 
#include <linux/fs.h> 

/* this is 32 bit long , where the major number get the 12 bit , and 20 for the minor */
dev_t dev = MKDEV(200,0);

/*
this allocate the number statically*/
static int __init pass_argc_init(void)
{   
    register_chrdev_region(dev,1,"ldd_chardev");
    printk(KERN_INFO "Major number = %d , Minor number : %d\n",MAJOR(dev),MINOR(dev));
    printk(KERN_INFO "Kernel Module Inserted Successfully...\n");
    return 0; /* Crucial return value for kernel execution stability */
}

/*
this is the module exit function
*/
static void __exit pass_argc_exit(void)
{   
    unregister_chrdev_region(dev,1);
    printk(KERN_INFO "Kernel Module Removed Successfully...\n");
}

module_init(pass_argc_init);
module_exit(pass_argc_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Aadarsh Mandal <aadarshmandal9354@gmail.com>");
MODULE_DESCRIPTION("A module allocating the major and minor number to the char device driver");
MODULE_VERSION("0:1.0");
