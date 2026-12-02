CC = gcc
CFLAGS = -Wall -pthread
BINS = thread_observe thread_ids two_threads thread_exit thread_attributes mutex_demo

all: $(BINS)

%: %.c
	$(CC) $< -o $@ $(CFLAGS)

clean:
	rm -f $(BINS)
