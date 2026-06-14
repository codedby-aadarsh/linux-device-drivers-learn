###  Introduction

- linux is primarily divided into the user space and the kernel space , where the user space applications communicates with the kernel space through a system call interface or C library standard APIs. Kernel space is where the linux kernel and Os operates, and provide it service. Its run on the exception level 1. ,where the user space applications runs on the exception level 0.
- **Kernel Modules :**  This are piece of programs that can be loaded and unloaded into the linux kernel on demand , without needing a reboot to take affect. They extend the functionality of the linux kernel. Where we can add the custom codes in the linux by two methods :
    1. By adding the codes in the kernel image itself, by adding it and recompiling the kernel.
    2. A more efficient way is to load the module in the kernel while its running. This process is called loading the module. A module is the code which we want to add.
- **Loadable kernel Modules(LKM) :** Since we are loading these codes at runtime, and they are not part of the official Linux kernel, these are called **loadable kernel modules** (LKM), which is different from the “base kernel”. The **base kernel** is located in the */boot directory* and is always loaded when we boot our machine, whereas LKMs are loaded after the base kernel is already loaded.
    - They serves various purpose:
        1. linux device drivers : A device driver is designed for a specific piece of hardware. The kernel uses it to communicate with that piece of hardware without having to know any details of how the hardware works.
        2. file system drivers : Every file system on the linux like the ext2 will have its own file system drivers, nfs one will have its own seperate driver.
        3. system calls : User space as you know interacts with the kernel space with the system calls, you can create your own system call or override the existing one if you dont like the behaviour of it.
- **Linux device drivers :** A device driver is a particular form of software application that is designed to enable interaction with hardware devices. Without the required device driver, the corresponding hardware device fails to work.
    
    A device driver usually communicates with the hardware by means of the communications subsystem or computer bus to which the hardware is connected. Device drivers are operating system-specific and hardware-dependent. A device driver acts as a translator between the hardware device and the programs or operating systems that use it.
    
    There are three kind of device drivers :
    
    1. **Character device** : A char file is a hardware file that reads/writes data in character by character fashion like the keyboard. If a user is using the char file to write the data , no other user can use the same char file to write data that blocks access to another user. Character files use synchronized Technic to write data. If you observe, char files are used for communication purposes, and they can not be mounted.
    2. **Block device :** These are the block devices like hdd , cd rom, which writes data in the bulk, and are cpu intensive. They rather writing data character by character , writes the data in the blocks. These device files are used to store data on real hardware and can be mounted so that we can access the data we have written.
    3. **Network device** : A network device is, so far as Linux’s network subsystem is concerned, an entity that sends and receives packets of data. This is normally a physical device such as an Ethernet card. Some network devices though are software only such as the loopback device which is used for sending data to yourself.
    

### First driver

- In the linux kernel module programming , it uses different set of kernel headers than the user space. Module code should not invoke user space Libraries or API or System calls. unlike the c function where the main is the entry point , and the code in that is executed sequentially, and exits at the end of the main funciton , but here are two seperate function are used for starting and ending.
1. Init function 
    
    This is the function that will execute first when the Linux device driver is loaded into the kernel. For example, when we load the driver using **`insmod`**, this function will execute. Please see below to know the syntax of this function.
    
    ```jsx
    // This function should register itself by using **`module_init()`** macro.
    static int __init hello_world_init(void) /* Constructor */
    {
    
    return 0;
    
    }
    
    module_init(hello_world_init);
    ```
    

### 2. Exit function

This is the function that will execute last when the Linux device driver is unloaded from the kernel. For example, when we unload the driver using **`rmmod`**, this function will execute. Please see below to know the syntax of this function.

```jsx
// This function should register itself by using **`module_exit()`** macro.
void __exit hello_world_exit(void)
{

}

module_exit(hello_world_exit);
```

- After this i wrote a simple hello world module , and used the above init and exit function , and created a makefile to compile that module , transfer it to the qemu distro by nfs ,and tested out , it ran sucessfully.
1. lsmod : this command lists the modules installed in the system currently.
2. rmmod <module_name.ko> : removes the modules out of the system. 
3. insmod <module_name.ko> : this module installs the module in the system. 
4. dmesg : you can read the kernel logs print by your modules here. 
5. modinfo : it give the information on the module to you. 

### 3. printk function

- This function is responsible to prints the logs when running the program , and you can acess this logs by entering the dmesg command. with the printk function , you classify the message according to the severity by associating the differnt logs level or priorities with the message.

| log level  | meaning  |
| --- | --- |
| **KERN_EMERG:** | Used for emergency messages, usually those that precede a crash. |
| **KERN_EMERG:** | A situation requiring immediate action. |
| **KERN_CRIT** | Critical conditions are often related to serious hardware or software failures. |
| **KERN_ERR:** | Used to report error conditions; device drivers often use KERN_ERR to report hardware difficulties. |
| **KERN_WARNING:** | Warnings about problematic situations that do not, in themselves, create serious problems with the system. |
| **KERN_NOTICE** | Situations that are normal, but still worthy of note. A number of security-related conditions are reported at this level. |
| **KERN_INFO** | Informational messages. Many drivers print information about the hardware they find at startup time at this level. |
| **KERN_DEBUG** | Used for debugging messages. |

```jsx
printk(KERN_INFO "Welcome To EmbeTronicX");
```

### The difference between printf and printk

- **`Printk()`** is a kernel-level function, which has the ability to print out to different log levels as defined in. We can see the prints using **`dmesg`** command.
- `printf()` will always print to a file descriptor – STD_OUT. We can see the prints in the STD_OUT console.

Note: In the newer Linux kernels, you can use the APIs below instead of this **`printk`**.

- **`pr_info`** – Print an info-level message. (ex. **`pr_info("test info message\n")`**).
- **`pr_cont`** – Continues a previous log message in the same line.
- **`pr_debug`** – Print a debug-level message conditionally.
- **`pr_err`** – Print an error-level message. (ex. **pr_err(“test error message\n”)**).
- **`pr_warn`** – Print a warning-level message.
---
## Passing arguments to the modules

- Just like in the c user space applications, we are able to pass the value or arguments to the function via the argc and argv arguments on the command line itself , we can also pass the arguments to the modules or change the value of its variables in it.
- There are these macros that lets you do that :

```jsx
module_param(name,type,permiss) -> defined in the linux/moduleparam.h
module_param_array()
module_param_cb()
// you should also know about the permission that you have to provide who can read and write your variables, you can also pass
// the 0644 and such as the permission the octal notation
```

- In order to do so, these are the following steps we do :
    1. Declare your variables in the code. 
    2. Then you have to call the above module macros depending on the type if you declared the int or other types you use the former and for latter you declare the array .
    
    ```jsx
    module_param(valueETX, int, S_IRUSR|S_IWUSR);                      //integer value
    module_param(nameETX, charp, S_IRUSR|S_IWUSR);                     //String
    module_param_array(arr_valueETX, int, NULL, S_IRUSR|S_IWUSR);      //Array of integers
    // * This will create a sysfs entry. (/sys/module/module_name/parameters/valueETX)
    // echo 3 > /sys/module/module_name/parameters/valueETX -> this way you pass the arguments
    ```
    
    1. Then you have to attach a callback function which tells or notify your module that the value of the variable have changed , if you dont provide it , then your program is blind to outside world , if someone modifies its argument it will not know. 
    
    ```c
    /* If you want to get a notification whenever the value got to change, we need to register our 
    handler function to its file operation structure first, inside this you pass your set  and get function defination 
    and following the prototype provided in the structure itself , but decalaring a struct variable
    */
    
    struct kernel_param_ops 
    {
     int (*set)(const char *val, const struct kernel_param *kp);
     int (*get)(char *buffer, const struct kernel_param *kp);
     void (*free)(void *arg);
    };
    
    const struct kernel_param_ops my_param_ops = 
    {
            .set = &notify_param, // this is your fucntion you have to define.
            .get = &param_get_int, // this is the standard defined function
    }
    // passing the struct to the module cb, so now
    module_param_cb(cb_valueETX, &my_param_ops, &cb_valueETX, S_IRUGO|S_IWUSR );
    ```
    
    - above is the flow for the callback function , for the cb_valueetx , so whernever you modify its value it runs the set function and there based on the values you can invoke the some actions.
---    

## Assigning the major/minor

### Character Device Drivers

Character drivers handle **byte-oriented devices**.

Examples:

- Serial drivers
- Audio drivers
- Video drivers
- Camera drivers
- Basic I/O drivers

Most Linux device drivers are character device drivers.

---

### Communication Path

Application ↔ Device File ↔ Device Driver ↔ Hardware Device

1. Application opens a device file.
2. Device file identifies the correct driver using major and minor numbers.
3. Driver communicates with the hardware.

---

### Device Files

Linux treats everything as a file. Hardware devices are accessed through special files called **device files**.

Examples:

- Keyboard
- Serial ports
- Hard disks
- Memory devices

Applications use standard system calls:

- open()
- read()
- write()
- close()

---

## Major Number and Minor Number

Linux identifies devices using: :

Example:

235:0

---

### Major Number

The major number identifies the driver associated with the device.

Characteristics:

- Represents a driver.
- Multiple devices can share the same major number.
- Listed in:

```bash
/proc/devices
```

Example:

```
235 Embetronicx_Dev
```

Here, 235 is the major number.

---

### Minor Number

The minor number identifies a specific device managed by a driver.

Purpose:

- Distinguishes multiple devices using the same driver.
- Allows one driver to control several devices.

Example:

```
235:0
235:1
235:2
235:3
```

All devices use the same driver (major 235) but represent different devices through different minor numbers.

---

### Device Number Type

Linux stores device numbers using:

```c
dev_t
```

Properties:

- 32-bit data type
- 12 bits → Major number
- 20 bits → Minor number

---

### Useful Macros

### Create Device Number

```c
MKDEV(major, minor)
```

Creates a dev_t value from major and minor numbers.

---

### Extract Major Number

```c
MAJOR(dev)
```

Returns the major number.

---

### Extract Minor Number

```c
MINOR(dev)
```

Returns the minor number.

---

### Allocating Device Numbers

Two methods:

### 1. Static Allocation

### 2. Dynamic Allocation

---

### Static Allocation

Function:

```c
register_chrdev_region()
```

Characteristics:

- Driver requests a specific major number.
- Allocation succeeds only if the requested number is available.
- Fixed major number.

Example:

Major = 235

Advantages:

- Predictable device number.

Disadvantages:

- Can fail if another driver already uses that number.
- Risk of conflicts.

---

### Dynamic Allocation

Function:

```c
alloc_chrdev_region()
```

Characteristics:

- Kernel automatically selects an available major number.
- Driver requests only:
    - Starting minor number
    - Number of devices

Advantages:

- Avoids conflicts.
- Recommended method.

Disadvantages:

- Major number changes between system boots.
- Device nodes cannot be created in advance.

---

### Static vs Dynamic Allocation

| Feature | Static | Dynamic |
| --- | --- | --- |
| Fixed Major Number | Yes | No |
| Risk of Conflict | Higher | Lower |
| Recommended | No | Yes |
| Kernel Chooses Number | No | Yes |
| Predictable Number | Yes | No |

---

### Checking Allocated Numbers

View registered device numbers:

```bash
cat /proc/devices
```

Search for a specific driver:

```bash
cat /proc/devices | grep DriverName
```

---

### Releasing Device Numbers

Regardless of allocation method, allocated numbers must be released when the module is unloaded.

Function:

```c
unregister_chrdev_region()
```

Typically called in:

- Module exit function
- Cleanup routine

---

### Important Observation

Allocating major/minor numbers does NOT create a device file.

After loading the driver:

```bash
ls /dev
```

You will not see your device file yet.

Device file creation is a separate step covered later using:

- device_create()
- class_create()
- mknod

---

## Device File Creation for Character Drivers (Linux)

### Purpose of Device Files

- Device files provide communication between **user-space applications** and **hardware** through the kernel.
- Applications interact with device files like regular files (read, write, `mmap`, etc.), while the kernel forwards requests to the appropriate device driver.
- Device files are stored in the **`/dev`** directory.

### Device File Characteristics

- Listed with `ls -l /dev/`.

```c
crw-------   1 root    root     10,   256 Jun 14 08:41 vga_arbiter
```

- Device type is shown by the first permission character:
    - `c` = Character device
    - `b` = Block device
- Instead of file size, listings show:
    - **Major number**: identifies the driver
    - **Minor number**: identifies the specific device instance
- Some entries in `/dev` are pseudo-devices (e.g., `/dev/null`) and do not correspond to physical hardware.

---

## Creating Device Files

Two methods are available:

1. **Manual creation**
2. **Automatic creation using udev**

---

### 1. Manual Device File Creation

### Command

```bash
mknod -m <permissions> <device_path> <c|b> <major> <minor>
```

Example:

```bash
sudo mknod -m 666 /dev/etx_device c 246 0
```

Parameters:

- `m` : permissions (optional)
- `c` : character device
- `b` : block device
- `major` : driver's major number
- `minor` : driver's minor number

Permissions can also be set later using `chmod`.

### Advantages

- Anyone can create the device file manually.
- Device files can be created before the driver is loaded.

### Example Workflow

1. Build the driver (`make`).
2. Load it (`insmod`).
3. Verify no device file exists in `/dev`.
4. Create the device file with `mknod`.
5. Confirm creation with `ls -l /dev/`.
6. Unload the driver (`rmmod`).

Example output:

```
crw-rw-rw- 1 root root 246, 0 etx_device
```

This indicates a character device with:

- Major number: `246`
- Minor number: `0`

---

### 2. Automatic Device File Creation

### Using udev

- **udev** is Linux's device manager.
- It automatically creates and removes device nodes in `/dev`.

### Required Steps

1. Include:
    - `linux/device.h`
    - `linux/kdev_t.h`
2. Create a device class.
3. Create the device within that class.

### Creating a Class

```c
struct class * class_create(struct module *owner,
                            const char *name);
```

Parameters:

- `owner` – module that owns the class
- `name` – class name

Purpose:

- Creates a `struct class`.
- Generates an entry under:
    
    ```
    /sys/class/
    ```
    
- The returned pointer should be validated using `IS_ERR()`.

---

### Key Takeaway

Assigning major/minor numbers alone does **not** create a device file. To make a character driver accessible from user space, a device node must be created either:

- **Manually** with `mknod`, or
- **Automatically** through **udev** using device classes and device creation APIs.

## File operation on the char device

## Overview

- This tutorial explains how Linux character device drivers support file operations such as:
    - `open`
    - `read`
    - `write`
    - `close` (`release`)
- To enable these operations, a driver must register:
    - A `cdev` structure
    - A `file_operations` structure

---

### `cdev` Structure

### Purpose

- Linux uses `struct inode` to represent files.
- Multiple open file descriptors can refer to the same inode.
- `struct cdev` is embedded within the inode and represents a character device inside the kernel.

### Important Fields

Only two fields typically need to be initialized by the driver:

- `owner` → usually set to `THIS_MODULE`
- `ops` → pointer to the driver's `file_operations` structure

### Allocation Methods

### 1. Runtime Allocation

```c
struct cdev *my_cdev = cdev_alloc();
my_cdev->ops = &my_fops;
```

### 2. Embedded Allocation

- Embed `struct cdev` inside a device-specific structure.
- Initialize it using:

```c
cdev_init(struct cdev *cdev,
          struct file_operations *fops);
```

## Registering the Device

After initialization, register the character device with:

```c
cdev_add(struct cdev *dev,
         dev_t num,
         unsigned int count);
```

### Parameters

- `dev` – the `cdev` structure
- `num` – first device number handled by the device
- `count` – number of device numbers associated with it

### Notes

- Check the return value for errors.
- After `cdev_add()`, the device becomes active and its file operations can be invoked.

### Removing the Device

```c
cdev_del(struct cdev *dev);
```

- Unregisters the character device.
- The `cdev` structure must not be accessed after deletion.

---

## `file_operations` Structure

### Purpose

- Connects system calls (`open`, `read`, `write`, etc.) to driver-specific functions.
- Consists of function pointers implementing supported operations.
- Unsupported operations should be set to `NULL`.

### Key Characteristics

- Often referred to as **fops**.
- Each open file instance is associated with a set of these operations.
- Functions implement kernel-level handling of file-related system calls.

### Common Operations

Examples include:

- `open`
- `read`
- `write`
- `unlocked_ioctl`
- `release` (close)
- `mmap`
- `poll`
- `fsync`

---

### `owner` Field in `file_operations`

```c
struct module *owner;
```

- Points to the kernel module that owns the operations.
- Prevents the module from being unloaded while its functions are in use.

---

### Key Takeaways

- Character drivers use **`cdev`** to represent devices in the kernel.
- A **`file_operations`** structure maps file-system operations to driver functions.
- Initialize `cdev`, assign `owner` and `ops`, then register it using `cdev_add()`.
- Remove the device with `cdev_del()`.
- `file_operations` is a table of callbacks implementing operations such as `open`, `read`, `write`, and `release`.

## communicating with the user space to kernel space dev file

### Overview

This tutorial continues a Linux character device driver series and demonstrates how to create a **simple functional driver without real hardware**.

The driver allows:

- A user-space application to **write data** to the driver through a device file.
- The driver to **store the data in kernel memory**.
- A user-space application to **read the stored data back** from the driver.

---

## Applications Involved

### User-Space Application

- Communicates with the driver using a device file.
- Uses standard system calls:
    - `open()`
    - `write()`
    - `read()`
    - `close()`

### Kernel-Space Program (Driver)

Implements corresponding file operations:

- Open driver
- Write driver
- Read driver
- Close driver

---

### Driver Concept

1. User writes data to the device file.
2. Driver copies the data from user space into kernel memory.
3. Driver stores the data in a kernel buffer.
4. When the device file is read, the driver copies the stored data back to user space.

---

## Kernel Functions Used

### `kmalloc()`

Allocates memory in kernel space.

**Prototype**

```c
void *kmalloc(size_t size, gfp_t flags);
```

**Key points**

- Similar to user-space `malloc()`.
- Memory is **not initialized**.
- Allocated memory is physically contiguous.
- Returns a pointer to allocated memory.

**Common allocation flags**

- `GFP_KERNEL` – normal kernel allocation, may sleep.
- `GFP_USER` – allocation on behalf of a user process.
- `GFP_ATOMIC` – cannot sleep; suitable for interrupt context.
- `GFP_HIGHUSER` – allocate from high memory.
- `GFP_NOIO` / `GFP_NOFS` – avoid I/O or filesystem operations.
- `GFP_NOWAIT` – do not sleep.

Additional flags can modify allocation behavior (e.g., high priority, no-fail, no-retry).

---

### `kfree()`

Frees memory previously allocated with `kmalloc()`.

**Prototype**

```c
void kfree(const void *objp);
```

**Argument**

- `objp` – pointer returned by `kmalloc()`.

---

### `copy_from_user()`

Copies data from user space to kernel space.

**Prototype**

```c
unsigned long copy_from_user(
    void *to,
    const void __user *from,
    unsigned long n
);
```

**Parameters**

- `to` – kernel-space destination.
- `from` – user-space source.
- `n` – number of bytes.

**Return value**

- Number of bytes not copied.
- Returns `0` on success.

---

### `copy_to_user()`

Copies data from kernel space to user space.

**Prototype**

```c
unsigned long copy_to_user(
    const void __user *to,
    const void *from,
    unsigned long n
);
```

**Parameters**

- `to` – user-space destination.
- `from` – kernel-space source.
- `n` – number of bytes.

**Return value**

- Number of bytes not copied.
- Returns `0` on success.

---

## File Operations

### `open()`

Executed when the device file is opened.

**Purpose**

- Allocates kernel memory using `kmalloc()`.
- Creates the buffer used to store data.

**Behavior**

- If memory allocation fails, returns an error.
- Otherwise logs that the device file was opened.

---

### `write()`

Executed when data is written to the device file.

**Purpose**

- Copies data from user space into the kernel buffer.

**Implementation**

- Uses `copy_from_user()`.

**Result**

- Data becomes available for later reads.

---

### `read()`

Executed when the device file is read.

**Purpose**

- Copies stored data from the kernel buffer to user space.

**Implementation**

- Uses `copy_to_user()`.

**Result**

- User application receives the previously written data.

---

### Key Takeaways

- The tutorial demonstrates a simple **character device driver** without hardware.
- Data transfer between user space and kernel space uses:
    - `copy_from_user()`
    - `copy_to_user()`
- Kernel memory management uses:
    - `kmalloc()`
    - `kfree()`
- Core driver operations implemented:
    - `open()`
    - `write()`
    - `read()`
    - `close()`
- The driver acts as a basic in-kernel storage buffer that echoes back data written by user applications.

## ioctl

---

### Kernel vs User Space Context

- Linux separates memory into:
    - **Kernel space**: for kernel, extensions, drivers.
    - **User space**: for applications.
- IOCTL is one of several IPC methods, alongside:
    - `procfs`, `sysfs`, `configfs`, `debugfs`, `sysctl`
    - UDP sockets, netlink sockets

---

### What IOCTL is Used For

- System call used to send **device-specific commands** to drivers.
- Useful when standard system calls are insufficient.
- Common real-world uses:
    - Ejecting CD/DVD media
    - Changing serial port baud rate
    - Adjusting audio volume
    - Reading/writing device registers

---

### Steps to Implement IOCTL

### 1. Define IOCTL Commands in Driver

- Use macros like:
    - `IO`, `IOW`, `IOR`, `IOWR`
- Format:
    - `__IOX(magic_number, command_number, data_type)`
- Components:
    - **Magic number**: identifies the driver’s IOCTL set
    - **Command number**: distinguishes operations
    - **Data type**: argument type passed
- Requires header:
    - `linux/ioctl.h`

---

### 2. Implement IOCTL Handler in Driver

- Define an IOCTL function:
    - Handles commands via a `switch(cmd)` statement
- Uses:
    - `copy_from_user()` for writing data from user space
    - `copy_to_user()` for reading data to user space
- Example behavior:
    - `WR_VALUE`: writes user data into kernel variable
    - `RD_VALUE`: reads kernel variable back to user space
- Registered in `file_operations`:
    - `.unlocked_ioctl = etx_ioctl`

---

### 3. Define IOCTL Commands in User Space

- Same macro definitions as in driver:
    - Must match exactly to ensure correct communication.

---

### 4. Use IOCTL System Call in User Application

- Function format:
    - `ioctl(fd, command, argument)`
- Parameters:
    - File descriptor of device
    - IOCTL command
    - Pointer to data
- Example usage:
    - Writing value to driver variable
    - Reading value back from driver

---

### Example Scenario in Article

- Driver contains a single integer variable.
- IOCTL is used to:
    - Modify the variable from user space
    - Retrieve its current value

---

### Key Takeaway

- IOCTL provides a **flexible mechanism for custom device operations**.
- It extends device driver functionality beyond standard read/write interfaces by enabling **structured command-based communication** between user applications and kernel drivers.