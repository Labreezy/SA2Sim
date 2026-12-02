main: main.cpp sa2.h
	g++ -std=c++23 -Iglm -g -Wno-narrowing main.cpp -o main -lstdc++exp

test: main
	./main
