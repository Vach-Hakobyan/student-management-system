
CC = gcc
CFLAGS = -Wall -Wextra -I/usr/include/postgresql
LIBS = -lpq

all: server

server: server.c
	$(CC) $(CFLAGS) server.c -o server $(LIBS)

clean:
	rm -f server
