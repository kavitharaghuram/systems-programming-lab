CC= gcc
CFLAGS= -Wall
ioapp: main.o input.o output.o
	$(CC) $(CFLAGS) main.o input.o output.o -o ioapp
main.o: main.c input.h output.h
	$(CC) $(CFLAGS) -c main.c
input.o: input.c input.h
	$(CC) $(CFLAGS) -c input.c
output.o: output.c output.h
	$(CC) $(CFLAGS) -c output.c
clean:
	rm -f *.o ioapp
