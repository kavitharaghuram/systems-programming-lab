CC= gcc
CFLAGS = -Wall

prog: main.o helper.o
	$(CC) $(CFLAGS) main.o helper.o -o prog
main.o: main.c
	$(CC) $(CFLAGS) -c main.c
helper.o: helper.c
	$(CC) $(CFLAGS) -c helper.c
clean:
	rm -f *.o prog

