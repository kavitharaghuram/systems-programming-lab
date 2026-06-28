CC= gcc
CFLAGS= -Wall
sum: sum.o
	$(CC) $(CFLAGS) sum.o -o sum
sum.o: sum.c
	$(CC) $(CFLAGS) -c sum.c
clean:
	rm -f *.o sum

