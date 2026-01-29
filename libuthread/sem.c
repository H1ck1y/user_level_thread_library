#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "private.h"
#include "queue.h"
#include "sem.h"
/*  https://blog.csdn.net/wukongmingjing/article/details/82887583 */
// https://stackoverflow.com/questions/1383363/is-my-spin-lock-implementation-correct-and-optimal

struct semaphore {
    int count;
    queue_t waiting;
    int lock;
    int is_destroyed;
    /* TODO Phase 3 */
};

void spinlock_lock(int *lock)
{
    while (__sync_lock_test_and_set(lock, 1)) {
        ; // busy wait
    }
}

void spinlock_unlock(int *lock)
{
    __sync_synchronize();
    *lock = 0;
}

sem_t sem_create(size_t count)
{
    preempt_disable();
    struct semaphore *sem = malloc(sizeof(*sem));
    sem->count = count;
    sem->waiting = queue_create();
    sem->lock = 0;
    sem->is_destroyed = 0;
    preempt_enable();
    return sem;
}

int sem_destroy(sem_t sem)
{
    if (sem == NULL)
        return -1;

    preempt_disable();
    spinlock_lock(&sem->lock);

    if (queue_length(sem->waiting) > 0) {
        spinlock_unlock(&sem->lock);
        preempt_enable();
        return -1;
    }

    sem->is_destroyed = 1;
    spinlock_unlock(&sem->lock);

    queue_destroy(sem->waiting);
    free(sem);
    preempt_enable();
    return 0;
}

int sem_down(sem_t sem)
{
    if (sem == NULL)
        return -1;

    preempt_disable();
    spinlock_lock(&sem->lock);
    if (sem->is_destroyed) {
        spinlock_unlock(&sem->lock);
        preempt_enable();
        return -1;
    }

    struct uthread_tcb *cur_t = uthread_current();
    int enqueued = 0;
    while (sem->count == 0) {
        if (!enqueued) {
            queue_enqueue(sem->waiting, cur_t);
            enqueued = 1;
        }
        spinlock_unlock(&sem->lock);
        uthread_block();
        spinlock_lock(&sem->lock);
        if (sem->is_destroyed) {
            spinlock_unlock(&sem->lock);
            preempt_enable();
            return -1;
        }
    }
    sem->count--;
    spinlock_unlock(&sem->lock);
    preempt_enable();
    return 0;
}

int sem_up(sem_t sem)
{
    if (sem == NULL)
        return -1;

    preempt_disable();
    spinlock_lock(&sem->lock);
    if (sem->is_destroyed) {
        spinlock_unlock(&sem->lock);
        preempt_enable();
        return -1;
    }

    struct uthread_tcb *wakeup = NULL;
    sem->count++;

    if (queue_dequeue(sem->waiting, (void **)&wakeup) == 0) {
        uthread_unblock(wakeup);
    }

    spinlock_unlock(&sem->lock);
    preempt_enable();
    return 0;
}
