#!/bin/bash 
# Ensure an argument was passed for the filename
if [ -z "$1" ]; then
    echo "Error: Please provide a module name. Example: ./script.sh pass_arg"
    exit 1
fi

echo "Populating current directory..."
echo "..........."

# 1. Generate the C Boilerplate using a Heredoc
cat << 'EOF' > "$1.c"
#include <linux/kernel.h> 
#include <linux/module.h>  
#include <linux/init.h> 
#include <linux/moduleparam.h> 

/*
this is the module init function
*/
static int __init pass_argc_init(void)
{
    printk(KERN_INFO "Kernel Module Inserted Successfully...\n");
    return 0; /* Crucial return value for kernel execution stability */
}

/*
this is the module exit function
*/
static void __exit pass_argc_exit(void)
{
    printk(KERN_INFO "Kernel Module Removed Successfully...\n");
}

module_init(pass_argc_init);
module_exit(pass_argc_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Aadarsh Mandal <aadarshmandal9354@gmail.com>");
MODULE_DESCRIPTION("A simple module allowing the passing of arguments");
MODULE_VERSION("0:1.0");
EOF

# 2. Generate the Makefile using a Heredoc (Literal Tabs Preserved below)
cat << EOF > Makefile
obj-m += $1.o

ifdef ARCH
  # Point to your Buildroot Kernel directory
  KDIR = /mnt/data/buildroot/output/build/linux-6.18.7/
else
  KDIR = /lib/modules/\$(shell uname -r)/build
endif
 
all:
	make -C \$(KDIR) M=\$(shell pwd) modules
 
clean:
	make -C \$(KDIR) M=\$(shell pwd) clean
EOF

echo "Done! Run 'make' to compile your new module."
exit 0