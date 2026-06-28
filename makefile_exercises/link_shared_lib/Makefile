CC= gcc
CFLAGS= -Wall -fPIC
TARGET= sortapp
SHARED=libsortutils.so
OBJ= bubblesort.o
all: $(TARGET) $(SHARED)

bubblesort.o: bubblesort.c sortutils.h
	$(CC) $(CFLAGS) -c bubblesort.c
$(SHARED): $(OBJ)
	$(CC) $(CFLAGS) -shared -o $(SHARED) $(OBJ)
main.o: main.c sortutils.h
	$(CC) $(CFLAGS) -c main.c
sortapp: main.o $(SHARED)
	$(CC) $(CFLAGS) main.o -L. -lsortutils -o sortapp
clean:
	rm -f *.o *.so sortapp
 
