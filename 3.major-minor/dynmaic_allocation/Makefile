obj-m += dynamic_major.o

ifdef ARCH
  # Point to your Buildroot Kernel directory
  KDIR = /mnt/data/buildroot/output/build/linux-6.18.7/
else
  KDIR = /lib/modules/$(shell uname -r)/build
endif
 
all:
	make -C $(KDIR) M=$(shell pwd) modules
 
clean:
	make -C $(KDIR) M=$(shell pwd) clean
