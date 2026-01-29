#include <stdio.h>
#include <stdlib.h>
#include <uthread.h>

// the expect output is
// preempt is false: stuck in thread1 while loop thread2 thread3 no chance to
// execute preempt is true: can get out of the loop and finish thread2 and
// thread3 first, then go back to the infinite while loop;

void thread3(void *arg)
{
    (void)arg;
    for (int i = 0; i < 5; i++) {
        printf("thread3 print %d\n", i);
        uthread_yield();
    }
    printf("thread3 done!\n");
}

void thread2(void *arg)
{
    (void)arg;
    for (int i = 0; i < 5; i++) {
        printf("thread2 print %d\n", i);
        uthread_yield();
    }
    printf("thread2 done!\n");
}

void thread1(void *arg)
{
    (void)arg;

    printf("[thread1] starting infinite loop\n");
    uthread_create(thread2, NULL);
    uthread_create(thread3, NULL);

    while (1) {
        ;
    }
}

int main(void)
{
    bool preempt = true;
    uthread_run(preempt, thread1, NULL);
    return 0;
}