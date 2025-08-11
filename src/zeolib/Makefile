LIBS = -lgd -L ../../lib -lzeo
CFLAGS = -Wall --std=gnu18
INC = -I ../../inc
CC = gcc $(CFLAGS)
SRC = $(shell /bin/ls -1 *.c 2>/dev/null)
OBJ = $(SRC:.c=.o)
LIB = zeo
LIBPATH = ../../lib
all: $(SRC) $(OBJ) lib

debug: CFLAGS += -DDEBUG -g
debug: DEBUG = debug
debug: $(SRC) $(OBJ) lib 

.c.o:
ifneq ($(MAKECMDGOALS),debug)
	@printf "[\033[0;33mCC\033[0m]   %-20s ... " "$<"
	@$(CC) $(INC) -c $< $(LIBS) 2>> errors && echo "\033[0;32mOK\033[0m" || echo "\033[0;31mFAIL\033[0m"
else
	$(CC)  $(INC) -c $<
endif

lib:
ifneq ($(MAKECMDGOALS),debug)
	@printf "[\033[1;33mAR\033[0m]   %-20s ... " "libzeo.a"
	@$(AR) rcs $(LIBPATH)/lib$(LIB).a $(OBJ) 2>> errors && echo "\033[1;32mOK\033[0m" || echo "\033[1;31mFAIL\033[0m"
else
	$(AR)  rcs $(LIBPATH)/lib$(LIB).a $(OBJ)
endif

clean:
	rm -f *.swp *.o $(LIBPATH)/lib$(LIB).a $(OBJ) core
