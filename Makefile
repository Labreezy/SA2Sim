main: main.cpp sa2.h
	g++ -std=c++23 -g -Wno-narrowing main.cpp -o main

test: main
	./main
