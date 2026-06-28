CC = gcc
CFLAGS= -Wall

libdata.a : x.o y.o
	ar rcs libdata.a x.o y.o
%.o: %.c
	$(CC) $(CFLAGS) -c $<
clean:
	rm -f *.a *.o

