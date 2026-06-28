CC= gcc
CFLAGS= -Wall
calc: calc.o
	$(CC) $(CFLAGS) calc.o -o calc
calc.o : calc.c
	$(CC) $(CFLAGS) -c calc.c
clean:
	rm -f *.o calc
