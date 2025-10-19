# POPESCU REBECA MARIA 312CA
CC = gcc
CFLAGS = -Wall -Wextra -lm

SRC=main.c
AUX1=functions.c
AUX2=commands.c
AUX3=memory.c
AUX4=files.c
TARGETS=image_editor
EXE=image_editor

build: $(SRC) $(AUX1) $(AUX2) $(AUX3) $(AUX4)
	$(CC) $(CFLAGS) $(SRC) $(AUX1) $(AUX2) $(AUX3) $(AUX4) -o $(EXE)

image_editor: main.c functions.c commands.c memory.c files.c
	$(CC) $(CFLAGS) main.c functions.c -o image_editor

pack:
	zip -FSr 312CA_RebecaPopescu_Tema2.zip README Makefile *.c *.h

clean:
	rm -f $(EXE) *.o

.PHONY: pack clean