sorting.exe: main.o deque.o sort.o
	gcc main.o deque.o sort.o -o sorting.exe

main.o: main.c deque.h sort.h
	gcc -c main.c -o main.o

deque.o: deque.c deque.h
	gcc -c deque.c -o deque.o

sort.o: sort.c sort.h deque.h
	gcc -c sort.c -o sort.o

run: sorting.exe
	./sorting.exe

clean:
	rm -f sorting.exe *.o