/*
 * Project: Lightweight Process Scheduler Simulation
 * Author: Ahmet Emin Satilmis
 * Description: Cooperative multitasking scheduler implementation using ucontext.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>
#include <unistd.h>

#define STACK_SIZE 1024 * 64
#define MAX_TASKS 5

typedef struct {
    int id;
    ucontext_t context;
    int is_active;
} TCB;

TCB tasks[MAX_TASKS];
ucontext_t main_context;
int current_task = -1;
int task_count = 0;

void os_init() {
    printf("[KERNEL] System Initialized.\n");
    for (int i = 0; i < MAX_TASKS; i++) {
        tasks[i].is_active = 0;
    }
}

void os_schedule() {
    int next_task = (current_task + 1) % task_count;
    
    printf("[SCHEDULER] Switching from Task %d to Task %d\n", 
           (current_task == -1 ? 0 : tasks[current_task].id), 
           tasks[next_task].id);

    int prev_task = current_task;
    current_task = next_task;

    if (prev_task == -1) {
        swapcontext(&main_context, &tasks[current_task].context);
    } else {
        swapcontext(&tasks[prev_task].context, &tasks[current_task].context);
    }
}

void os_yield() {
    printf("   -> Task %d yielding CPU...\n", tasks[current_task].id);
    os_schedule();
}

void os_create_task(void (*func)(), int id) {
    if (task_count >= MAX_TASKS) {
        printf("[ERROR] Max tasks reached!\n");
        return;
    }

    TCB *tcb = &tasks[task_count];
    getcontext(&tcb->context);

    tcb->context.uc_stack.ss_sp = malloc(STACK_SIZE);
    tcb->context.uc_stack.ss_size = STACK_SIZE;
    tcb->context.uc_link = &main_context;

    makecontext(&tcb->context, func, 0);

    tcb->id = id;
    tcb->is_active = 1;
    task_count++;
    
    printf("[KERNEL] Task %d Created.\n", id);
}

void task_A() {
    for (int i = 0; i < 3; i++) {
        printf("Task A is running (Step %d)...\n", i + 1);
        sleep(1);
        os_yield();
    }
    printf("Task A Finished.\n");
}

void task_B() {
    for (int i = 0; i < 3; i++) {
        printf("Task B is processing data (Step %d)...\n", i + 1);
        sleep(1);
        os_yield();
    }
    printf("Task B Finished.\n");
}

int main() {
    os_init();

    os_create_task(task_A, 101);
    os_create_task(task_B, 102);

    printf("[KERNEL] Starting Scheduler...\n");
    
    current_task = -1;
    os_schedule();

    printf("[KERNEL] All tasks completed. System shutdown.\n");
    return 0;
}