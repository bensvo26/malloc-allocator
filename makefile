CC=gcc
CFLAGS=-Wall -Wextra -fPIC -g
LDFLAGS=-shared

all: libmalloc.so

libmalloc.so: mem_alloc.o
	$(CC) $(LDFLAGS) -o libmalloc.so mem_alloc.o

mem_alloc.o: mem_alloc.c mem_alloc.h
	$(CC) $(CFLAGS) -c mem_alloc.c

clean:
	rm -f *.o *.so test