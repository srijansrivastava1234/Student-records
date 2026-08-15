CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = student_records

SRCS = main.c student.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) temp.dat

.PHONY: all clean
