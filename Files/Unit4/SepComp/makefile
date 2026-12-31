# makefile for prog7

prog7: prog7.o prime.o
	gcc -o prog7 prog7.o prime.o

prog7.o: prog7.c prime.h
	gcc -c prog7.c

prime.o: prime.c prime.h
	gcc -c prime.c