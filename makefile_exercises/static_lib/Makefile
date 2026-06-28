CC= gcc
CFLAGS= -Wall

libab.a: a.o b.o
	ar rcs libab.a a.o b.o
%.o: %.c
	$(CC) $(CFLAGS) -c $<
clean:
	rm -f *.o *.a
