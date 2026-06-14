#include <linux/kernel.h> 
#include <linux/module.h>  
#include <linux/init.h> 
#include <linux/moduleparam.h> 
#include <linux/device.h>
#include <linux/kdev_t.h>
#include <linux/fs.h>

dev_t dev =0;
static struct class* dev_class;

/*
this is the module init function
*/
static int __init pass_argc_init(void)
{   
    /*  Allocating the major and minor number    */
    if(alloc_chrdev_region(&dev,0,1,"embdevc_dev")<0){
        printk(KERN_INFO "failed to assign a major and minor number\n");
        return -1;
    }
    pr_info("Major : %d & Minor : %d\n",MAJOR(dev),MINOR(dev));

    /*  creating struct class, this part defines a structure under sys/class   */
    dev_class = class_create("embdevc_class");
    if(IS_ERR(dev_class)){
        pr_info("cant create the struct class for device\n");
        goto rdevice;
    }

    /* Creating device */
    if(IS_ERR(device_create(dev_class,NULL,dev,NULL,"embdevc_device"))){
        pr_info("failed to create the devie file\n");
        goto rclass;
    }

    printk(KERN_INFO "Kernel Module Inserted Successfully...\n");
    return 0; /* Crucial return value for kernel execution stability */

rdevice:
    class_destroy(dev_class);

rclass:
    unregister_chrdev_region(dev,1);
    return -1;
}


/*
this is the module exit function
*/
static void __exit pass_argc_exit(void)
{   
    device_destroy(dev_class,dev);
    class_destroy(dev_class);
    unregister_chrdev_region(dev,1);
    printk(KERN_INFO "Kernel Module Removed Successfully...\n");
}

module_init(pass_argc_init);
module_exit(pass_argc_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Aadarsh Mandal <aadarshmandal9354@gmail.com>");
MODULE_DESCRIPTION("A simple module allowing the passing of arguments");
MODULE_VERSION("0:1.0");
