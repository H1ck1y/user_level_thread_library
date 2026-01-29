#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include <queue.h>

#define TEST_ASSERT(assert)                                                    \
    do {                                                                       \
        printf("ASSERT: " #assert " ... ");                                    \
        if (assert) {                                                          \
            printf("PASS\n");                                                  \
        } else {                                                               \
            printf("FAIL\n");                                                  \
            exit(1);                                                           \
        }                                                                      \
    } while (0)

/* Create */
void test_create(void)
{
    queue_t q;

    fprintf(stderr, "*** TEST create ***\n");

    TEST_ASSERT((q = queue_create()) != NULL);
    queue_destroy(q);
}

void test_destroy(void)
{
    fprintf(stderr, "*** TEST destroy ***\n");

    // parameter is null
    TEST_ASSERT(queue_destroy(NULL) == -1);

    queue_t q = queue_create();
    TEST_ASSERT(q != NULL);

    int ret = queue_destroy(q);
    TEST_ASSERT(ret == 0);

    q = queue_create();
    int a = 0;
    queue_enqueue(q, &a);

    // cannot destroy non-empty queue
    ret = queue_destroy(q);
    TEST_ASSERT(ret == -1);

    void *de;
    queue_dequeue(q, &de);
    TEST_ASSERT(de == &a);

    // now can destroy after dequeue
    ret = queue_destroy(q);
    TEST_ASSERT(ret == 0);
}

void test_enqueue(void)
{
    fprintf(stderr, "*** TEST enqueue***\n");
    // check parameter
    char a = 'a';
    TEST_ASSERT(queue_enqueue(NULL, &a) == -1);
    TEST_ASSERT(queue_enqueue(NULL, NULL) == -1);
    queue_t q = queue_create();
    TEST_ASSERT(queue_enqueue(q, NULL) == -1);

    int b = 1;
    TEST_ASSERT(queue_enqueue(q, &b) == 0);
    TEST_ASSERT(queue_length(q) == 1);

    int c = 2, d = 3;
    TEST_ASSERT(queue_enqueue(q, &c) == 0);
    TEST_ASSERT(queue_enqueue(q, &d) == 0);
    TEST_ASSERT(queue_length(q) == 3);

    void *out;
    queue_dequeue(q, &out);
    TEST_ASSERT(*(int *)out == b);
    queue_dequeue(q, &out);
    TEST_ASSERT(*(int *)out == c);
    queue_dequeue(q, &out);
    TEST_ASSERT(*(int *)out == d);

    TEST_ASSERT(queue_length(q) == 0);
    TEST_ASSERT(queue_destroy(q) == 0);
}

void test_dequeue(void)
{
    fprintf(stderr, "*** TEST dequeue***\n");

    int a = 1;
    queue_t q = queue_create();
    TEST_ASSERT(queue_dequeue(NULL, (void **)&a) == -1);
    TEST_ASSERT(queue_dequeue(q, NULL) == -1);

    // dequeue empty
    TEST_ASSERT(queue_dequeue(q, (void **)&a) == -1);

    char b = 'b', c = 'c', d = 'd';
    queue_enqueue(q, &b);
    queue_enqueue(q, &c);
    queue_enqueue(q, &d);
    TEST_ASSERT(queue_length(q) == 3);

    void *data;
    TEST_ASSERT(queue_dequeue(q, &data) == 0);
    TEST_ASSERT(*(char *)data == b);
    TEST_ASSERT(queue_length(q) == 2);

    TEST_ASSERT(queue_dequeue(q, &data) == 0);
    TEST_ASSERT(*(char *)data == c);
    TEST_ASSERT(queue_length(q) == 1);

    TEST_ASSERT(queue_dequeue(q, &data) == 0);
    TEST_ASSERT(*(char *)data == d);
    TEST_ASSERT(queue_length(q) == 0);

    TEST_ASSERT(queue_dequeue(q, &data) == -1);
    TEST_ASSERT(queue_destroy(q) == 0);
}

void test_delete1(void)
{
    fprintf(stderr, "*** TEST delete ***\n");

    int a = 1;
    queue_t q = queue_create();
    TEST_ASSERT(queue_delete(NULL, &a) == -1);
    TEST_ASSERT(queue_delete(q, NULL) == -1);

    // delete on an empty queue
    TEST_ASSERT(queue_delete(q, &a) == -1);

    int b = 2, c = 3, d = 4, e = 5;
    queue_enqueue(q, &b);
    queue_enqueue(q, &c);
    queue_enqueue(q, &d);
    queue_enqueue(q, &e);
    TEST_ASSERT(queue_length(q) == 4);

    // delete node in between
    TEST_ASSERT(queue_delete(q, &c) == 0);
    TEST_ASSERT(queue_delete(q, &d) == 0);
    TEST_ASSERT(queue_length(q) == 2);

    void *data;
    queue_dequeue(q, &data);
    TEST_ASSERT(data == &b);
    queue_dequeue(q, &data);
    TEST_ASSERT(data == &e);
    TEST_ASSERT(queue_length(q) == 0);
    TEST_ASSERT(queue_destroy(q) == 0);
}

void test_delete2(void)
{
    fprintf(stderr, "*** TEST delete2 ***\n");
    // delete head and tail
    queue_t q = queue_create();
    int a = 1, b = 2, c = 3, d = 4;
    queue_enqueue(q, &a);
    queue_enqueue(q, &b);
    queue_enqueue(q, &c);
    queue_enqueue(q, &d);
    TEST_ASSERT(queue_delete(q, &a) == 0);
    TEST_ASSERT(queue_delete(q, &d) == 0);

    void *data;
    queue_dequeue(q, &data);
    TEST_ASSERT(data == &b);
    queue_dequeue(q, &data);
    TEST_ASSERT(data == &c);
    TEST_ASSERT(queue_length(q) == 0);
    TEST_ASSERT(queue_destroy(q) == 0);
}

void test_delete3(void)
{
    fprintf(stderr, "*** TEST delete3 ***\n");
    // only one node
    queue_t q = queue_create();
    int a = 1;
    queue_enqueue(q, &a);
    TEST_ASSERT(queue_delete(q, &a) == 0);

    TEST_ASSERT(queue_length(q) == 0);

    void *data;
    TEST_ASSERT(queue_dequeue(q, &data) == -1);
    TEST_ASSERT(queue_destroy(q) == 0);
}

void print(queue_t q, void *data)
{
    (void)q;
    int *val = (int *)data;
    printf("value: %d\n", *val);
}

void delete (queue_t q, void *data) { queue_delete(q, data); }

void test_iterate()
{
    fprintf(stderr, "*** TEST iterate ***\n");

    // check parameter
    TEST_ASSERT(queue_iterate(NULL, print) == -1);
    queue_t q = queue_create();
    TEST_ASSERT(queue_iterate(q, NULL) == -1);

    // empty
    TEST_ASSERT(queue_iterate(q, print) == 0);
    TEST_ASSERT(queue_length(q) == 0);

    // normal case
    int a = 1, b = 2, c = 3, d = 4;
    queue_enqueue(q, &a);
    queue_enqueue(q, &b);
    queue_enqueue(q, &c);
    queue_enqueue(q, &d);
    TEST_ASSERT(queue_length(q) == 4);
    TEST_ASSERT(queue_iterate(q, print) == 0);

    // test if resistant to delete
    TEST_ASSERT(queue_iterate(q, delete) == 0);
    TEST_ASSERT(queue_length(q) == 0);
    TEST_ASSERT(queue_destroy(q) == 0);
}

/* Enqueue/Dequeue simple */
void test_queue_simple(void)
{
    int data = 3, *ptr;
    queue_t q;

    fprintf(stderr, "*** TEST queue_simple ***\n");

    q = queue_create();
    queue_enqueue(q, &data);
    queue_dequeue(q, (void **)&ptr);
    TEST_ASSERT(ptr == &data);
    queue_destroy(q);
}

void testlenght(void)
{
    TEST_ASSERT(queue_length(NULL) == -1);

    queue_t q = queue_create();
    TEST_ASSERT(queue_length(q) == 0);
    TEST_ASSERT(queue_destroy(q) == 0);
}

int main(void)
{
    test_create();
    test_queue_simple();
    test_destroy();
    test_enqueue();
    test_dequeue();
    test_delete1();
    test_delete2();
    test_delete3();
    testlenght();
    test_iterate();

    return 0;
}
