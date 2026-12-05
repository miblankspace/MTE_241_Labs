#include "main.h"
#include <stdio.h>
#include "kernel.h"

extern void runFirstThread(void);

static uint32_t* last_stack; // address of the last stack allocation
static uint32_t* pool_bottom; // lowest valid address of the stack pool
thread kthreads[MAX_THREADS];	// array of threads
int current_thread = 0;
static int num_threads = 0;
int kernel_running = 0;

void osKernelInitialize(void)
{
	uint32_t* msp_init = *(uint32_t**)0x0;
	last_stack = msp_init;
	pool_bottom = (uint32_t*)((uint32_t)msp_init - POOL_SIZE);
	current_thread = 0;
	num_threads = 0;
	kernel_running = 0;
}

uint32_t* allocateStack(void)
{
	uint32_t* new_top = (uint32_t*)((uint32_t)last_stack - STACK_SIZE);
	if ((uint32_t)new_top - STACK_SIZE < (uint32_t)pool_bottom)
	{
		return NULL;
	}
	last_stack = new_top;
	return new_top;
}

int osCreateThread(void (*fcn)(void*), void* p_args)
{
	return osCreateThreadWithDeadline(fcn, p_args, DEFAULT_TIMESLICE);
}

int osCreateThreadWithDeadline(void (*fcn)(void*), void* p_args, uint32_t timeslice)
{
	if (num_threads >= MAX_THREADS)
	{
		return 0;
	}

	uint32_t* sp = allocateStack();
	if (sp == NULL)
	{
		return 0;
	}
	*(--sp) = 1<<24;
	*(--sp) = (uint32_t)fcn;
	for (int i = 0; i < 5; i++) {
	  *(--sp) = 0xA;
	}

	*(--sp) = (uint32_t)p_args; // load pointer parameter into R0

	for (int i = 0; i < 8; i++) {
	    *(--sp) = 0xA;
	}

	kthreads[num_threads].sp = sp;
	kthreads[num_threads].thread_function = fcn;
	kthreads[num_threads].timeslice = timeslice;
	kthreads[num_threads].time_remaining = timeslice;
	num_threads += 1;
	return 1;
}

void osKernelStart(void)
{
	kernel_running = 1;
	__asm volatile ("SVC #3");
}

void osSched(void)
{
	kthreads[current_thread].sp = (uint32_t*)(__get_PSP() - 8*4);
	current_thread = (current_thread + 1) % num_threads;
	kthreads[current_thread].time_remaining = kthreads[current_thread].timeslice;
	__set_PSP((uint32_t)kthreads[current_thread].sp);
}

void osYield(void)
{
	__asm volatile ("SVC #5");
}

void SVC_Handler_Main(unsigned int *svc_args)
{
	unsigned int svc_number;
	/*
	* Stack contains:
	* r0, r1, r2, r3, r12, r14, the return address and xPSR
	* First argument (r0) is svc_args[0]
	*/
	svc_number = ( ( char * )svc_args[ 6 ] )[ -2 ] ;
	switch( svc_number )
	{
		case 0:
			printf("Engineering is so cool and so chill. I love engineering.\r\n");
			break;
		case 1:
			printf("I AM CRASHING OUT! GET ME OUT.\r\n");
			break;
		case RUN_FIRST_THREAD:
			__set_PSP((uint32_t)kthreads[current_thread].sp);
			runFirstThread();
			break;
		case YIELD:
			//Pend an interrupt to do the context switch
			SCB->ICSR |= 1<<28;
			__asm("isb");
			break;
		case 17: //17 is sort of arbitrarily chosen
			printf("Success!\r\n");
			break;
		default: /* unknown SVC */
			break;
	}
}
