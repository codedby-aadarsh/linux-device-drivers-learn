obj-m += kernelspace.o

ifdef ARCH
  # Point to your Buildroot Kernel directory
  KDIR = /mnt/data/buildroot/output/build/linux-6.18.7/
else
  KDIR = /lib/modules/$(shell uname -r)/build
endif
 
all:
	make -C $(KDIR) M=$(shell pwd) modules
	arm-unknown-linux-gnueabi-gcc userspace.c -o userspace
 
clean:
	make -C $(KDIR) M=$(shell pwd) clean
  rm -f userspace
