#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/moduleparam.h>

int ValueEtx, cbValueEtx =0, arrEtx[4];
char *nameEtx;
 
/*
* This is how you pass the arguments to the module , like in the C function we have 
* command line arguments , argc and argv. But here by doing this creates a subdirectory 
* for the modules under the /sys/modules.
* Here you pass the name of the  variable and its type, and permissions too.
* charp means the argument is a char pointer
*/
module_param(ValueEtx,int,S_IRUSR|S_IWUSR);
module_param(nameEtx,charp,S_IRUSR|S_IWUSR);
module_param_array(arrEtx,int,NULL,S_IRUSR|S_IWUSR);


static int notify_param(const char *val , const struct kernel_param *kp){
    int res = param_set_int(val,kp);
    if(res == 0){
        printk(KERN_INFO "call back function is called\n");
        printk(KERN_INFO "new value of the cbvalueEtx = %d\n",cbValueEtx);
        return 0;
    }
    return -1; 
}

/*
* call back function to notify the change of variable
*/
const struct kernel_param_ops param_ops = {
    .set = &notify_param,
    .get = &param_get_int,
};

module_param_cb(cbValueEtx,&param_ops,&cbValueEtx,S_IRUGO|S_IWUSR);

/*
this is the module init function
*/
static int __init pass_argc_init(void){
    int i;
    printk(KERN_INFO "ValueETX = %d  \n", ValueEtx);
    printk(KERN_INFO "cb_valueETX = %d  \n", cbValueEtx);
    printk(KERN_INFO "NameETX = %s \n", nameEtx);
    for (i = 0; i < (sizeof(arrEtx) / sizeof (int)); i++) {
            printk(KERN_INFO "Arr_value[%d] = %d\n", i, arrEtx[i]);
    }
    printk(KERN_INFO "Kernel Module Inserted Successfully...\n");
    return 0;
}
/*
* this is the module exit function
*/
static void __exit pass_argc_exit(void){
    printk(KERN_INFO "Kernel Module Removed Successfully...\n");
}




module_init(pass_argc_init);
module_exit(pass_argc_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Aadarsh Mandal <aadarshmandal9354@gmail.com>");
MODULE_DESCRIPTION("A simple module allowing the passing of arguments");
MODULE_VERSION("0:1.0");