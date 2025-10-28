# Makefile for linked list implementation and test file
# <Nmachi Igwe>

CC = gcc
CFLAGS = -std=c99 -Wall -Werror -g
TARGET = list

# Default rule
$(TARGET): list.o main.o
	$(CC) $(CFLAGS) list.o main.o -o $(TARGET)

# Compile object files
list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c

main.o: main.c list.h
	$(CC) $(CFLAGS) -c main.c

# Clean rule
clean:
	rm -f *.o $(TARGET)
