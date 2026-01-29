# Target library
lib := libuthread.a
CC := gcc
CFLAGS := -Wall -Wextra -Werror -g


all: $(lib)


$(lib): queue.o uthread.o context.o preempt.o sem.o
	ar rcs libuthread.a queue.o uthread.o context.o preempt.o sem.o

queue.o: queue.c queue.h
	$(CC) $(CFLAGS) -c queue.c -o queue.o

uthread.o: uthread.c queue.h uthread.h private.h
	$(CC) $(CFLAGS) -c uthread.c -o uthread.o

context.o: context.c private.h uthread.h
	$(CC) $(CFLAGS) -c context.c -o context.o	

preempt.o: preempt.c private.h uthread.h
	$(CC) $(CFLAGS) -c preempt.c -o preempt.o

sem.o: sem.c private.h uthread.h sem.h
	$(CC) $(CFLAGS) -c sem.c -o sem.o

clean:
	rm -f queue.o libuthread.a uthread.o context.o sem.o preempt.o
## TODO: Phase 1
