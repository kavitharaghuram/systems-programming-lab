CC= gcc
CFLAGS= -Wall

test: test.o
	$(CC) $(CFLAGS) test.o -o test
test.o: test.c
	$(CC) $(CFLAGS) -c test.c
clean:
	rm -f *.o test

