#!/bin/bash

QEMU=~/emulator/qemu/bin/qemu-system-loongarch64

${QEMU} -M virt -cpu la464 -smp 1 -m 4G \
	-kernel ./obj/ucore-kernel-initrd \
	-nographic \
	-serial mon:stdio \
	-append "console=ttyS0" 
	
#	-s -S monitor stdio
#	-d in_asm \
#	-D qemu_log.log \
