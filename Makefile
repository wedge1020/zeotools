SHELL = /bin/bash -e
INC = -I inc/
CCFLAGS = -Wall 
OPTS =
CC = gcc $(CCFLAGS) $(OPTS) $(INC)
OBJ = 
AR = ar
DEBUG = 
PROJ = zeotools
LIBS = src
UNIT = 
ALL = $(LIBS) $(UNIT)
BIN = 
default: libs
debug: libs-debug

libs-debug: CC += -DDEBUG -g
libs-debug: DEBUG = debug
libs-debug: libs

libs:
	@mkdir -p bin lib
	@for i in $(LIBS); do make -C $$i $(DEBUG); done

clean:
	@for i in $(ALL); do make -C $$i clean; done
	@rm -f bin/* lib/*

save: clean
	@echo "Archiving the project ..."
	@(cd ..; tar cf $(PROJ)-`date +%Y%m%d-%H`.tar $(PROJ))
	@echo "Compressing the archive ..."
	@gzip -f -9 ../$(PROJ)-*.tar
	@echo "Setting Permissions ..."
	@chmod 600 ../$(PROJ)-*.gz

help:
	@echo
	@echo "******************************[ zeotools ]******************************"
	@echo "** make                     - build everything                        **"
	@echo "** make debug               - build everything with debug symbols     **"
	@echo "**                                                                    **"
	@echo "** make libs                - build all supporting libraries          **"
	@echo "** make libs-debug          - build all libraries with debug symbols  **"
	@echo "**                                                                    **"
	@echo "** make save                - create a backup archive                 **"
	@echo "**                                                                    **"
	@echo "** make clean               - clean; remove all objects/compiled code **"
	@echo "** make help                - this information                        **"
	@echo "************************************************************************"
