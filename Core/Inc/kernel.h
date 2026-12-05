#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>

#define STACK_SIZE 0x400
#define POOL_SIZE 0x4000
#define RUN_FIRST_THREAD 0x3
#define MAX_THREADS ((POOL_SIZE / STACK_SIZE) - 1)
#define YIELD 0x5
#define DEFAULT_TIMESLICE 5 //ms

uint32_t* allocateStack(void);

typedef struct k_thread{
	uint32_t* sp;
	void (*thread_function)(void*);
	uint32_t timeslice; //ms
	uint32_t time_remaining; //ms
}thread;

extern thread kthreads[MAX_THREADS];
extern int current_thread;
extern int kernel_running;

void osKernelInitialize(void);
int osCreateThread(void (*fcn)(void*), void* p_args);
int osCreateThreadWithDeadline(void (*fcn)(void*), void* p_args, uint32_t timeslice);
void osKernelStart(void);
void osSched(void);
void osYield(void);
void SVC_Handler_Main(unsigned int *svc_args);

#endif
