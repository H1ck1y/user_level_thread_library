#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "queue.h"

struct node {
    void *data;
    struct node *next;
};

struct queue {
    struct node *head;
    struct node *tail;
    int number;
};

queue_t queue_create(void)
{
    queue_t new_queue = malloc(sizeof(struct queue));
    new_queue->head = NULL;
    new_queue->tail = NULL;
    new_queue->number = 0;
    return new_queue;
}

int queue_destroy(queue_t queue)
{
    /* TODO Phase 1 */

    if (queue == NULL) {
        return -1;
    }
    if (queue->head == NULL && queue->tail == NULL && queue->number == 0) {
        free(queue);
        return 0;
    } else {
        return -1;
    }
}

int queue_enqueue(queue_t queue, void *data)
{
    /* TODO Phase 1 */
    if (data == NULL || queue == NULL) {
        return -1;
    }
    struct node *newnode = malloc(sizeof(struct node));

    // update newnode
    newnode->data = data;
    newnode->next = NULL;

    // update previous tail
    if (queue->number == 0) {
        queue->head = newnode;
    } else {
        queue->tail->next = newnode;
    }

    // updata queue
    queue->tail = newnode;
    queue->number += 1;
    return 0;
}

int queue_dequeue(queue_t queue, void **data)
{
    // check argument
    if (data == NULL || queue == NULL) {
        return -1;
    }

    // check empty
    if (queue->number == 0) {
        return -1;
    }

    struct node *item = queue->head;
    *data = item->data;

    queue->head = item->next;
    queue->number -= 1;
    if (queue->head == NULL) {
        // only have 1 element
        queue->tail = NULL;
    }
    free(item);
    return 0;
    /* TODO Phase 1 */
}

int queue_delete(queue_t queue, void *data)
{
    if (data == NULL || queue == NULL) {
        return -1;
    }
    struct node *current_node = queue->head;
    struct node *prev = NULL;
    while (current_node != NULL && current_node->data != data) {
        prev = current_node;
        current_node = current_node->next;
    }

    // do not find node
    if (current_node == NULL) {
        return -1;
    }
    // delete headnode
    if (current_node == queue->head) {
        queue->head = current_node->next;
        if (queue->head == NULL) {
            // only one node
            queue->tail = NULL;
        }

    } else if (current_node == queue->tail) {
        // delete last node
        queue->tail = prev;
        if (prev == NULL) {
            queue->head = NULL;
        } else {
            prev->next = NULL;
        }

    } else {
        // delete node in between
        prev->next = current_node->next;
    }

    free(current_node);
    queue->number--;
    return 0;
}

int queue_iterate(queue_t queue, queue_func_t func)
{
    /* TODO Phase 1 */
    if (queue == NULL || func == NULL) {
        return -1;
    }
    struct node *current_node = queue->head;
    while (current_node != NULL) {
        // prevent current being deleted
        struct node *next = current_node->next;
        func(queue, current_node->data);
        current_node = next;
    }
    return 0;
}

int queue_length(queue_t queue)
{
    if (queue == NULL) {
        return -1;
    }

    return queue->number;
    /* TODO Phase 1 */
}
