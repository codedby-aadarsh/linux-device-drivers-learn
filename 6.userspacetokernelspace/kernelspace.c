#include <linux/kernel.h> 
#include <linux/module.h>  
#include <linux/init.h> 
#include <linux/device.h>
#include <linux/kdev_t.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/err.h>

dev_t dev =0;
static struct class* dev_class;
static struct cdev etx_cdev;
uint8_t *kernel_buffer;
size_t mem_size = 128;

/*
* function prototypes
*/
static int __init pass_argc_init(void);
static void __exit pass_argc_exit(void);
static int etx_open(struct inode* inode , struct file* file);
static ssize_t etx_write(struct file *file,const char __user *user, size_t len, loff_t * off);
static ssize_t etx_read(struct file *file, char __user *user, size_t len, loff_t * off);
static int etx_release(struct inode* inode, struct file* file);


static struct file_operations fops ={
.owner = THIS_MODULE,
.read = etx_read,
.write = etx_write,
.release = etx_release,
.open = etx_open
};

/*
** This function will be called when we open the Device file
*/
static int etx_open(struct inode *inode, struct file *file)
{  
        pr_info("Driver Open Function Called...!!!\n");
        return 0;
}

/*
** This function will be called when we close the Device file
*/
static int etx_release(struct inode *inode, struct file *file)
{
        pr_info("Driver Release Function Called...!!!\n");
        return 0;
}
/*
** This function will be called when we read the Device file
*/
static ssize_t etx_read(struct file *filp, char __user *buf, size_t len, loff_t *off)
{       
        if(copy_to_user(buf, kernel_buffer,len))
        {
            pr_info("reading failed from the user space\n");
        }
        pr_info("Driver Read Function Called...!!!\n");
        return 0;
}
/*
** This function will be called when we write the Device file
*/
static ssize_t etx_write(struct file *filp, const char __user *buf, size_t len, loff_t *off)
{       if(copy_from_user(kernel_buffer,buf,mem_size))
        {
            pr_info("writing to the user space failed\n");
        }
        pr_info("Driver Write Function Called...!!!\n");
        return len;
}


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

    /* cdev init */
    cdev_init(&etx_cdev,&fops);

    /* cdev add : you have init your cdev with the file operations, calling this makes it alive immediately */
    if((cdev_add(&etx_cdev,dev,1))<0){
        pr_info("can't add the cdev\n");
        goto rclass;
    }

    /*  creating struct class, this part defines a structure under sys/class   */
    dev_class = class_create("embdevc_class");
    if(IS_ERR(dev_class)){
        pr_info("cant create the struct class for device\n");
        goto rcdevdel;
    }

    /* Creating device */
    if(IS_ERR(device_create(dev_class,NULL,dev,NULL,"embdevc_device"))){
        pr_info("failed to create the devie file\n");
        goto rdevice;
    }

    /*  allocating physical memory  */
    if((kernel_buffer = kmalloc(mem_size,GFP_KERNEL))==0)
    {
        pr_info("buffer allocation failed\n");
        goto rdevice;
    }
    strncpy(kernel_buffer,"hello world from kernel space",mem_size);
    printk(KERN_INFO "Kernel Module Inserted Successfully...\n");
    return 0; /* Crucial return value for kernel execution stability */

rcdevdel:
    cdev_del(&etx_cdev);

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
    kfree(kernel_buffer);
    device_destroy(dev_class,dev);
    class_destroy(dev_class);
    cdev_del(&etx_cdev);
    unregister_chrdev_region(dev,1);
    printk(KERN_INFO "Kernel Module Removed Successfully...\n");
}

module_init(pass_argc_init);
module_exit(pass_argc_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Aadarsh Mandal <aadarshmandal9354@gmail.com>");
MODULE_DESCRIPTION("A simple module allowing communication with the user space by the standard read , write , open system calls");
MODULE_VERSION("0:1.0");
