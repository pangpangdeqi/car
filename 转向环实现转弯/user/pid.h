#ifndef __PID_H_
#define __PID_H_

typedef struct{
	float target;
	float actual;
	float out;
	
	float kp;
	float ki;
	float kd;
	
	float error0;
	float error1;
	float errorint;
	
	float outmax;
	float outmin;
}pid_t;

void pid_update(pid_t*p);
void pid_Init(pid_t*p);

#endif
