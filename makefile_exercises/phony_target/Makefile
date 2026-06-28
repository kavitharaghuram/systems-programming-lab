CC= gcc
CFLAGS= -Wall

prog: x.o y.o
	$(CC) $(CFLAGS) x.o y.o -o prog
x.o: x.c
	$(CC) $(CFLAGS) -c x.c
y.o: y.c
	$(CC) $(CFLAGS) -c y.c
z.o: z.c
	$(CC) $(CFLAGS) -c z.c
.PHONY: z
z: z.o
	@echo "z built"
clean:
	rm *.o prog
