CC= gcc 
CFLAGS= -Wall

hello: hello.o
	$(CC) $(CFLAGS) hello.o -o hello
hello.o: hello.c hello.h
	$(CC) $(CFLAGS) -c hello.c
clean: 
	rm -f *.o hello
