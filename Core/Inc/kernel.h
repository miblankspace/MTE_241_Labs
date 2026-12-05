#ifndef KERNEL_H
#define KERNEL_H

#define STACK_SIZE 0x400
#define RUN_FIRST_THREAD 0x3

uint32_t* allocateStack(void);

typedef struct k_thread{
	uint32_t* sp;
	void (*thread_function)(void*);
}thread;

void osKernelInitialize(void);
int osCreateThread(void (*fcn)(void*));
void osKernelStart(void);
void SVC_Handler_Main(unsigned int *svc_args);

#endif
