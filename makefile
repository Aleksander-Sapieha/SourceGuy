all: the_adventure brainfuck kraft JSSDD basic_games

the_adventure:
	mkdir -p build/2026
	nasm -f elf64 src/2026/l_the_adventure.asm -o build/2026/l_the_adventure.o
	ld build/2026/l_the_adventure.o -o build/2026/l_the_adventure
	rm build/2026/l_the_adventure.o

basic_games:
	mkdir -p build/2026
	g++ src/2026/basic_games.cpp -nostartfiles -nostdlib -o build/2026/basic_games

brainfuck:
	mkdir -p build/2026
	g++ src/2026/brainfuck.cpp -nostartfiles -nostdlib -o build/2026/brainfuck

kraft:
	mkdir -p build/2026
	g++ src/2026/kraft.cpp -nostartfiles -nostdlib -o build/2026/kraft

JSSDD:
	mkdir -p build/2026
	cp src/2026/JSSDD.js build/2026/JSSDD.js

clean:
	rm -rf build