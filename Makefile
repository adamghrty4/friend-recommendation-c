CC = gcc
CFLAGS = -Wall -std=c99

all: recommend

recommend: src/main.c
	$(CC) $(CFLAGS) src/main.c -o recommend

clean:
	rm -f recommend
