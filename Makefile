





ALL: src/main.c passtr.o
	$(CC) src/main.c passtr.o -o passtr_demo
    
passtr.o: src/passtr.c src/passtr.h
	$(CC) -c src/passtr.c -o passtr.o
    
CLEAN:
	$(RM) src/*.o

