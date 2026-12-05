#include <ultra64.h>

typedef struct {
	OSThread *next;
	OSPri priority;
} ThreadQueueTail;

ThreadQueueTail D_800363A0_36FA0 = {NULL, -1};
OSThread *__osRunQueue = (OSThread *)&D_800363A0_36FA0;
OSThread *__osActiveQueue = (OSThread *)&D_800363A0_36FA0;
OSThread *__osRunningThread = NULL;
OSThread *D_800363B4_36FB4 = NULL;
