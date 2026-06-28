CC= gcc
CFLAGS= -Wall
welcome: welcome.o
	$(CC) $(CFLAGS) welcome.o -o welcome
welcome.o: welcome.c
	$(CC) $(CFLAGS) -c welcome.c
clean:
	rm -f *.o welcome
