AS = /usr/bin/nasm
CC = gcc

ASFLAGS = -g -f elf64
CFLAGS = -no-pie -g

SRCS = lab.s
OBJS = $(SRCS:.s=.o)

EXE = lab

all: $(EXE)

clean:
	rm -f $(EXE) $(OBJS)

$(EXE): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@ -lm

.s.o: 
	$(AS) $(ASFLAGS) $< -o $@
