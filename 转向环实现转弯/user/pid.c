#include "stm32f10x.h"                  // Device header
#include "pid.h"

void pid_Init(pid_t*p)
{
	p->target=0;
	p->actual=0;
	p->out=0;
	p->error0=0;
	p->error1=0;
	p->errorint=0;
}

void pid_update(pid_t*p)
{
	p->error1=p->error0;
	p->error0=p->target - p->actual;
	
	if(p->ki!=0)
	{
		p->errorint+=p->error0;
	}
	else
	{
		p->errorint=0;
	}
	p->out=p->kp*p->error0
	      +p->ki*p->errorint
	      +p->kd*(p->error0+p->error1);
	
	if(p->out > p->outmax){p->out = p->outmax;}
	if(p->out > p->outmin){p->out = p->outmin;}
	
}
