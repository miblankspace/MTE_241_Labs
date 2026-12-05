#ifndef KERNEL_H
#define KERNEL_H

#define STACK_SIZE 0x400
#define POOL_SIZE 0x4000
#define RUN_FIRST_THREAD 0x3
#define MAX_THREADS ((POOL_SIZE / STACK_SIZE) - 1)
#define YIELD 0x5

uint32_t* allocateStack(void);

typedef struct k_thread{
	uint32_t* sp;
	void (*thread_function)(void*);
}thread;

void osKernelInitialize(void);
int osCreateThread(void (*fcn)(void*));
void osKernelStart(void);
void osSched(void);
void osYield(void);
void SVC_Handler_Main(unsigned int *svc_args);

#endif
