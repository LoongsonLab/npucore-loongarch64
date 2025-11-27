# NPUcore-LoongArch

本仓库以2021届系统能力大赛西北工业大学队伍的作品为基础，参考清华大学ucore项目，在`LoongArch`架构下基于`qemu-9.2`成功运行。

## 项目简介

工程文件结构如下。

```c
.
├── bin
│   ├── mksfs
│   ├── sfs.img
│   └── swap.img
├── kern
│   ├── debug
│   │   ├── assert.h
│   │   ├── kdebug.c
│   │   ├── kdebug.h
│   │   ├── kmonitor.c
│   │   ├── kmonitor.h
│   │   ├── panic.c
│   │   └── stab.h
│   ├── driver
│   │   ├── clock.c
│   │   ├── clock.h
│   │   ├── console.c
│   │   ├── console.h
│   │   ├── ide.c
│   │   ├── ide.h
│   │   ├── intr.c
│   │   ├── intr.h
│   │   ├── picirq.c
│   │   ├── picirq.h
│   │   ├── ramdisk.c
│   │   └── ramdisk.h
│   ├── fs
│   │   ├── devs
│   │   │   ├── dev.c
│   │   │   ├── dev_disk0.c
│   │   │   ├── dev.h
│   │   │   ├── dev_stdin.c
│   │   │   └── dev_stdout.c
│   │   ├── file.c
│   │   ├── file.h
│   │   ├── fs.c
│   │   ├── fs.h
│   │   ├── iobuf.c
│   │   ├── iobuf.h
│   │   ├── sfs
│   │   │   ├── bitmap.c
│   │   │   ├── bitmap.h
│   │   │   ├── sfs.c
│   │   │   ├── sfs_fs.c
│   │   │   ├── sfs.h
│   │   │   ├── sfs_inode.c
│   │   │   ├── sfs_io.c
│   │   │   └── sfs_lock.c
│   │   ├── sysfile.c
│   │   ├── sysfile.h
│   │   └── vfs
│   │       ├── inode.c
│   │       ├── inode.h
│   │       ├── vfs.c
│   │       ├── vfsdev.c
│   │       ├── vfsfile.c
│   │       ├── vfs.h
│   │       ├── vfslookup.c
│   │       └── vfspath.c
│   ├── include
│   │   ├── asm
│   │   │   ├── loongisa_csr.h
│   │   │   └── regdef.h
│   │   ├── atomic.h
│   │   ├── defs.h
│   │   ├── dirent.h
│   │   ├── elf.h
│   │   ├── error.h
│   │   ├── glue_pgmap.h
│   │   ├── list.h
│   │   ├── loongarch.h
│   │   ├── loongarch_tlb.h
│   │   ├── stat.h
│   │   ├── stdarg.h
│   │   └── unistd.h
│   ├── init
│   │   ├── entry.S
│   │   └── init.c
│   ├── libs
│   │   ├── hash.c
│   │   ├── printfmt.c
│   │   ├── rand.c
│   │   ├── rb_tree.c
│   │   ├── rb_tree.h
│   │   ├── readline.c
│   │   ├── skew_heap.h
│   │   ├── stdio.c
│   │   ├── stdio.h
│   │   ├── stdlib.h
│   │   ├── string.c
│   │   ├── string.h
│   │   ├── util.c
│   │   └── util.h
│   ├── mm
│   │   ├── default_pmm.c
│   │   ├── default_pmm.h
│   │   ├── kmalloc.c
│   │   ├── kmalloc.h
│   │   ├── la64_tlb.c
│   │   ├── memlayout.h
│   │   ├── mmu.h
│   │   ├── pmm.c
│   │   ├── pmm.h
│   │   ├── vmm.c
│   │   └── vmm.h
│   ├── process
│   │   ├── entry.S
│   │   ├── fork.S
│   │   ├── proc.c
│   │   ├── proc.h
│   │   └── switch.S
│   ├── schedule
│   │   ├── default_sched.c
│   │   ├── default_sched.h
│   │   ├── sched.c
│   │   └── sched.h
│   ├── sync
│   │   ├── check_sync.c
│   │   ├── monitor.c
│   │   ├── monitor.h
│   │   ├── sem.c
│   │   ├── sem.h
│   │   ├── sync.h
│   │   ├── wait.c
│   │   └── wait.h
│   ├── syscall
│   │   ├── syscall.c
│   │   └── syscall.h
│   └── trap
│       ├── exception.S
│       ├── loongarch_trapframe.h
│       ├── trap.c
│       └── trap.h
├── libs
│   ├── atomic.h
│   ├── defs.h
│   ├── dirent.h
│   ├── elf.h
│   ├── error.h
│   ├── hash.c
│   ├── list.h
│   ├── printfmt.c
│   ├── rand.c
│   ├── riscv.h
│   ├── sbi.h
│   ├── stat.h
│   ├── stdarg.h
│   ├── stdint.h
│   ├── stdio.h
│   ├── stdlib.h
│   ├── string.c
│   ├── string.h
│   ├── unistd.h
│   └── util.h
├── Makefile
├── README.MD
├── run.sh
├── tools
│   ├── gdbinit
│   ├── initrd_piggy.S.in
│   ├── kernel.ld
│   ├── mksfs
│   ├── mksfs.c
│   └── piggy.S.in
└── user
    ├── _archive
    │   └── test.txt
    ├── badarg.c
    ├── cat.c
    ├── echo.c
    ├── exit.c
    ├── faultread.c
    ├── faultreadkernel.c
    ├── forktest.c
    ├── forktree.c
    ├── hello.c
    ├── libs
    │   ├── dir.c
    │   ├── dir.h
    │   ├── file.c
    │   ├── file.h
    │   ├── initcode.S
    │   ├── lock.h
    │   ├── panic.c
    │   ├── printfmt.c
    │   ├── stdio.c
    │   ├── stdio.h
    │   ├── string.c
    │   ├── string.h
    │   ├── syscall.c
    │   ├── syscall.h
    │   ├── ulib.c
    │   ├── ulib.h
    │   ├── umain.c
    │   └── user.ld
    ├── ls.c
    ├── pgdir.c
    ├── pwd.c
    ├── sh.c
    ├── sleep.c
    ├── spin.c
    ├── waitkill.c
    └── yield.c
```

### 环境配置

1、克隆仓库

```bash
git clone https://github.com/LoongsonLab/npucore-loongarch64.git
```

2、安装qemu-9.2或以上

```bash
# 下载源码
## 从官方仓库克隆
git clone https://github.com/qemu/qemu.git
cd qemu
## 下载稳定版压缩包
wget https://download.qemu.org/qemu-9.2.0.tar.xz
tar xvJf qemu-7.0.0.tar.xz
cd qemu-9.2.0
# 基础配置
./configure --target-list=loongarch64-softmmu --prefix=/path/to/your/install/directory
# 安装
make -j$(nproc)
sudo make install
# 验证安装
qemu-system-loongarch64 --version
```

如果在 `./configure` 阶段报告缺少库或工具，请根据错误提示安装对应的开发包。

3、下载交叉编译器，可使用以下命令进行安装

```bash
wget https://ftp.loongnix.cn/toolchain/gcc/release/loongarch/gcc8/loongson-gnu-toolchain-8.3-x86_64-loongarch64-linux-gnu-rc1.6.tar.xz
tar xvf ./loongson-gnu-toolchain-8.3-x86_64-loongarch64-linux-gnu-rc1.6.tar.xz
```

### 实验运行

进入主目录，运行命令。

```bash
export PATH=/path/to/your/cross-tools/bin:$PATH
make
```

即可编译完成。

运行命令。

```bash
./run.sh
```

即可在qemu-9.2中启动，可在当前终端中查看打印消息，并进行实验操作。

如显示无法找到`emu-system-loongarch64`，请在`run.sh`中修改变量`QEMU`为本机`QEMU`安装路径。

若要进行前期课程实验，请修改`Makefile`中对应`LAB`参数，选择实验运行。
