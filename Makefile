# Simple Makefile for Project 2B
CC = gcc
CFLAGS = -std=c99 -Wall

all: sdes_hash

sdes_hash: proj2B_cbc_hash.c proj1B_sdes.c
	$(CC) $(CFLAGS) -o sdes_hash proj2B_cbc_hash.c proj1B_sdes.c

run:
	./sdes_hash plaintext.txt 1010000010

clean:
	rm -f sdes_hash *.o
