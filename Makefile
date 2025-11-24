# compiler and flgags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

# target name
TARGET = parser

# source and object files
SRCS = main.c scanner.c parser.c node.c tree.c
OBJS = $(SRCS:.c=.o)

# target
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# compile source files to object files
%.o: %.c node.h scanner.h parser.h tree.h
	$(CC) $(CFLAGS) -c $< -o $@

# make clean
clean:
	rm -f $(OBJS) $(TARGET)
