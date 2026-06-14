#!/bin/bash
echo "running make now......"
make
echo ""
echo "#################"
echo "copying file now to the nfs host..." 
path=/mnt/data/qemu-shared-buildroot
cp $(pwd)/*.ko $path
echo ""
echo "#################"
echo "cleaning generated files...."
make clean
exit