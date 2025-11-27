#include <defs.h>
#include <loongarch.h>
#include <asm/loongisa_csr.h>
#include <picirq.h>
#include <trap.h>
#include <defs.h>
#include <loongarch.h>
#include <asm/loongisa_csr.h>
#include <picirq.h>
#include <trap.h>
#include <kdebug.h>
#include <pmm.h>
#include <vmm.h>
#include <proc.h>
#include <sched.h>
#include <ide.h>
#include <fs.h>


int kern_init(void) __attribute__((noreturn));
void grade_backtrace(void);
static void lab1_switch_test(void);

void setup_exception_vector()
{
    extern unsigned char exception_handler[];
    extern unsigned char tlbrefill_handler[];
    extern unsigned char tlbrefill_redirector[];
    unsigned long long isTLBR=0x1;
    __csrwr_d(exception_handler, LISA_CSR_EBASE);
    __csrwr_d(((unsigned long long)tlbrefill_redirector|isTLBR), LISA_CSR_KS3);
    __csrwr_d((unsigned long long)tlbrefill_handler & 0x0fffffffffffffff, LISA_CSR_RFBASE);
}

int
kern_init(void) {
    setup_exception_vector();
    tlb_invalidate_all();
    extern char edata[], end[];
    memset(edata, 0, end - edata);
    // cons_init();                // init the console

    const char *message = "(THU.CST) os is loading ...";
    pic_init();                 // init interrupt controller
    cons_init();                // init the console
    clock_init();               // init clock interrupt
    kprintf("%s\n\n", message);
    print_kerninfo();
    
    pmm_init();                 // init physical memory management

    vmm_init();                 // init virtual memory management
    sched_init();
    proc_init();                // init process table
    kprintf("\nOK3\n");
    ide_init();                 // init ide devices
    fs_init();
    
    //LAB1: CAHLLENGE 1 If you try to do it, uncomment lab1_switch_test()
    // user/kernel mode switch test
    //lab1_switch_test();
    intr_enable();              // enable irq interrupt
    cpu_idle();                 // run idle process
}

static void
lab1_print_cur_status(void) {
    static int round = 0;
    round ++;
}

static void
lab1_switch_to_user(void) {
    //LAB1 CHALLENGE 1 : TODO
}

static void
lab1_switch_to_kernel(void) {
    //LAB1 CHALLENGE 1 :  TODO
}

static void
lab1_switch_test(void) {
    lab1_print_cur_status();
    kprintf("+++ switch to  user  mode +++\n");
    lab1_switch_to_user();
    lab1_print_cur_status();
    kprintf("+++ switch to kernel mode +++\n");
    lab1_switch_to_kernel();
    lab1_print_cur_status();
}