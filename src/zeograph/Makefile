LIBS = -lgd -L ../../lib -lzeo
CFLAGS = -Wall --std=gnu18
INC = -I ../../inc
CC = gcc $(CFLAGS)
SRC = $(shell /bin/ls -1 *.c 2>/dev/null)
OBJ = $(SRC:.c=.o)
BIN = zeograph
BINPATH = ../../bin
all: $(SRC) $(OBJ) $(BIN) 

debug: CFLAGS += -DDEBUG -g
debug: DEBUG = debug
debug: $(SRC) $(OBJ) $(BIN) 

.c.o:
ifneq ($(MAKECMDGOALS),debug)
	@printf "[\033[0;33mCC\033[0m]   %-20s ... " "$<"
	@$(CC) $(INC) -c $< $(LIBS) 2>> errors && echo "\033[0;32mOK\033[0m" || echo "\033[0;31mFAIL\033[0m"
else
	$(CC)  $(INC) -c $<
endif

$(BIN):
ifneq ($(MAKECMDGOALS),debug)
	@printf "[\033[1;33mLD\033[0m]   %-20s ... " "$(BIN)"
	@$(CC) $(INC) -o $(BINPATH)/$(BIN) $(OBJ) $(LIBS) 2>> errors && echo "\033[1;32mOK\033[0m" || echo "\033[1;31mFAIL\033[0m"
else
	$(CC)  -o $(BINPATH)/$(BIN) $(OBJ) $(LIBS)
endif

clean:
	rm -f .*.sw[op] *.save* *~ $(OBJ) $(BIN) $(BINPATH)/$(BIN) out* core err*
