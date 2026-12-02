CC = gcc
CFLAGS = -Wall
SRCS = $(wildcard *.c)
BINS = $(SRCS:.c=)

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS) student.txt student_copy.txt
	rm -rf my_lab
