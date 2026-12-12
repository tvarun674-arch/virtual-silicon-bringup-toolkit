CC=gcc
CXX=g++
bringup: src/main.cpp src/diag.c src/diag.h
	$(CC) -std=c11 -Wall -Wextra -Werror -O2 -c src/diag.c -o diag.o
	$(CXX) -std=c++17 -Wall -Wextra -Werror -O2 src/main.cpp diag.o -o bringup
test: bringup
	python -m unittest discover -s tests -v
