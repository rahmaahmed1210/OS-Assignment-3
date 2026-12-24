# Makefile for minishell
# type "make" to build, "make clean" to remove generated files

CC = gcc
CFLAGS = -Wall -g

minishell: shell.tab.c lex.yy.c main.c executor.c builtins.c shell.h
	$(CC) $(CFLAGS) -o minishell main.c executor.c builtins.c shell.tab.c lex.yy.c

shell.tab.c shell.tab.h: shell.y
	bison -d shell.y

lex.yy.c: shell.l shell.tab.h
	flex shell.l

clean:
	rm -f minishell shell.tab.c shell.tab.h lex.yy.c
