#include "main.h"
#include <stdio.h>
#include "kernel.h"

extern void runFirstThread(void);

static uint32_t* last_stack; // address of the last stack allocation
static uint32_t* pool_bottom; // lowest valid address of the stack pool
thread kthread;	// single thread for now

void osKernelInitialize(void)
{
	uint32_t* msp_init = *(uint32_t**)0x0;
	last_stack = msp_init;
	pool_bottom = (uint32_t*)((uint32_t)msp_init - 0x4000);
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

int osCreateThread(void (*fcn)(void*))
{
	uint32_t* sp = allocateStack();
	if (sp == NULL)
	{
		return 0;
	}
	*(--sp) = 1<<24; //A magic number, this is xPSR
	*(--sp) = (uint32_t)fcn; //the function name

	for(int i=0;i<14;i++)
	{
	  *(--sp)=0xA;
	}

	kthread.sp = sp;
	kthread.thread_function = fcn;
	return 1;
}

void osKernelStart()
{
	__asm volatile ("SVC #3");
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
			__set_PSP((uint32_t)kthread.sp);
			runFirstThread();
			break;
		case 17: //17 is sort of arbitrarily chosen
			printf("Success!\r\n");
			break;
		default: /* unknown SVC */
			break;
	}
}
