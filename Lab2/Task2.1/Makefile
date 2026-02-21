#
# Makefile
#

all: simplesync-mutex simplesync-atomic

simplesync-mutex: simplesync-mutex.o
	gcc -Wall -O2 -pthread -o simplesync-mutex simplesync-mutex.o

simplesync-atomic: simplesync-atomic.o
	gcc -Wall -O2 -pthread -o simplesync-atomic simplesync-atomic.o

simplesync-mutex.o: simplesync.c
	gcc -Wall -O2 -pthread -DSYNC_MUTEX -c -o simplesync-mutex.o simplesync.c

simplesync-atomic.o: simplesync.c
	gcc -Wall -O2 -pthread -DSYNC_ATOMIC -c -o simplesync-atomic.o simplesync.c

clean:
	rm -f simplesync-mutex.o simplesync-mutex simplesync-atomic.o simplesync-atomic