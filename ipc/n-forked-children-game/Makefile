all: 
	gcc -Wall -o parent parent1.c
	gcc -Wall -o child child1.c
	gcc -Wall -o dummy dummy1.c
run: all
	./parent 10
clean:
	-rm -f parent child dummy childpid.txt dummycpid.txt
