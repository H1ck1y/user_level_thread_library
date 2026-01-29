#include <assert.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

#include "private.h"
#include "queue.h"
#include "uthread.h"

#define STACK_SIZE 4096

struct uthread_tcb *current_thread;
struct uthread_tcb *main_thread;
static queue_t readyqueue;
static queue_t blockqueue;
static queue_t zombiequeue;

typedef enum uthread_state { READY, RUNNING, BLOCKED, DIED } state;

struct uthread_tcb {
    uthread_ctx_t context;
    void *stack;
    state sta;
};

struct uthread_tcb *uthread_current(void)
{
    /* TODO Phase 2/3 */
    return current_thread;
}

void uthread_yield(void)
{
    preempt_disable();

    struct uthread_tcb *next_thread;
    struct uthread_tcb *old_thread;
    old_thread = current_thread;
    if (old_thread == NULL) {
        return;
    }

    if (queue_dequeue(readyqueue, (void **)&next_thread) == -1 ||
        next_thread == NULL) {
        /*no thread in it*/
        return;
    }

    old_thread->sta = READY;
    queue_enqueue(readyqueue, old_thread);

    next_thread->sta = RUNNING;
    current_thread = next_thread;
    uthread_ctx_switch(&old_thread->context, &next_thread->context);

    preempt_enable();
}

void uthread_exit(void)
{
    preempt_disable();

    struct uthread_tcb *curr = current_thread;
    struct uthread_tcb *next_thread;

    curr->sta = DIED;
    queue_enqueue(zombiequeue, curr);

    /* execute the rest thread in the ready queue when function return*/
    if (queue_dequeue(readyqueue, (void **)&next_thread) == 0) {
        current_thread = next_thread;
        next_thread->sta = RUNNING;
        uthread_ctx_switch(&curr->context, &next_thread->context);
        preempt_enable();
    } else {
        /* go back to scheduler to free memory*/
        current_thread = NULL;
        setcontext(&main_thread->context);
    }
}

int uthread_create(uthread_func_t func, void *arg)
{
    preempt_disable();
    struct uthread_tcb *newt = malloc(sizeof(*newt));
    if (newt == NULL) {
        return -1;
    }

    newt->stack = uthread_ctx_alloc_stack();
    if (newt->stack == NULL) {
        return -1;
    }
    uthread_ctx_init(&newt->context, newt->stack, func, arg);
    newt->sta = READY;
    queue_enqueue(readyqueue, newt);
    preempt_enable();
    return 0;
}

int uthread_run(bool preempt, uthread_func_t func, void *arg)
{
    struct uthread_tcb *next_thread;
    main_thread = malloc(sizeof(*main_thread));
    if (main_thread == NULL) {
        return -1;
    }

    readyqueue = queue_create();
    blockqueue = queue_create();
    zombiequeue = queue_create();

    // printf("preempt = %d\n", preempt);
    preempt_start(preempt);

    getcontext(&main_thread->context);
    uthread_create(func, arg);
    queue_dequeue(readyqueue, (void **)&next_thread);
    next_thread->sta = RUNNING;
    current_thread = next_thread;
    uthread_ctx_switch(&main_thread->context, &next_thread->context);

    struct uthread_tcb *died;
    /*come back to here if nothing in ready queue*/
    while (queue_dequeue(zombiequeue, (void **)&died) == 0) {
        uthread_ctx_destroy_stack(died->stack);
        free(died);
    }

    queue_destroy(zombiequeue);
    queue_destroy(readyqueue);
    queue_destroy(blockqueue);
    free(main_thread);

    preempt_stop();

    return 0;
}

void uthread_block(void)
{
    preempt_disable();
    struct uthread_tcb *old = current_thread;
    old->sta = BLOCKED;
    queue_enqueue(blockqueue, old);
    struct uthread_tcb *next_thread;
    if (queue_length(readyqueue) > 0) {
        queue_dequeue(readyqueue, (void **)&next_thread);
        next_thread->sta = RUNNING;
        current_thread = next_thread;
        uthread_ctx_switch(&old->context, &next_thread->context);
        preempt_enable();
    } else {
        // nothing to execute
        current_thread = NULL;
        setcontext(&main_thread->context);
        ;
    }
}

void uthread_unblock(struct uthread_tcb *uthread)
{
    preempt_disable();

    queue_delete(blockqueue, uthread);
    uthread->sta = READY;
    queue_enqueue(readyqueue, uthread);

    preempt_enable();
}
