CC = gcc
CFLAGS = -Wall -Wextra
BINS = page_count mmap_file mmap_mode_demo mprotect_demo

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) mapped_demo.txt map_mode.txt
