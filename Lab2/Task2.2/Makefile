#
# Makefile
#

all: mandel

mandel: mandel-lib.o mandel.o
	gcc -Wall -O2 -pthread -o mandel mandel-lib.o mandel.o

mandel-lib.o: mandel-lib.h mandel-lib.c
	gcc -Wall -O2 -pthread -c -o mandel-lib.o mandel-lib.c

mandel.o: mandel.c
	gcc -Wall -O2 -pthread -c -o mandel.o mandel.c

clean:
	rm -f mandel mandel.o mandel-lib.o