SHELL = /bin/bash -e
INC = -I ../inc/
CFLAGS = -Wall 
OPTS =
CC = gcc $(CFLAGS) $(OPTS) $(INC)
PARTS = $(shell /bin/ls -1Adr * | grep -v 'Makefile' | grep -v 'lib' | grep -v 'mon')
DEBUG = 
default: lib tools

debug: CC += -DDEBUG -g
debug: DEBUG = debug
debug: lib tools

lib:
	@make -C zeolib $(DEBUG)

tools: lib
	@for i in $(PARTS); do make -C $$i $(DEBUG); done

clean:
	@for i in $(PARTS) zeolib; do make -C $$i clean; done
