all: uniform-length

uniform-length: uniform_length_lines.o main.o
	gcc -o $@ $^

uniform_length_lines.o: uniform_length_lines.c
	gcc -c $<

main.o: main.c
	gcc -c $<

debug: main.c uniform_length_lines.c
	gcc -ggdb3 -z lazy -o uniform_length_lines $^

clean:
	rm -f uniform_length_lines *.o
