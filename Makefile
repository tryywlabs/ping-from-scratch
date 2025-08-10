flags=-O2 -Wall -std=c23
ldflags=-lbu

.PHONY: all clean

all: clean ping

ping: ping.i
	cc $(flags) $^ -o $@ $(ldflags)

ping.o: ping.c ping.h
	cc $(flags) -c $<

clean:
	rm -f ping.o ping