addressBook.out: src/*.c include/*.h
	gcc -Wall -Wextra src/*.c -o addressBook.out

run: addressBook.out
	./addressBook.out

clean:
	rm -f addressBook.out
