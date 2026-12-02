#include <stdio.h>
#include <stddef.h>

static size_t pages_needed(size_t bytes, size_t page_size)
{
    return (bytes + page_size - 1) / page_size;
}

int main(void)
{
    const size_t address_space = 65536;
    const size_t page_size = 4096;
    const size_t text_size = 32768;
    const size_t data_size = 16386;
    const size_t stack_size = 15870;

    size_t text_pages = pages_needed(text_size, page_size);
    size_t data_pages = pages_needed(data_size, page_size);
    size_t stack_pages = pages_needed(stack_size, page_size);
    size_t total_pages = text_pages + data_pages + stack_pages;
    size_t available_pages = address_space / page_size;

    printf("Page size: %zu bytes\n", page_size);
    printf("Available pages: %zu\n", available_pages);
    printf("Text: %zu bytes -> %zu pages\n", text_size, text_pages);
    printf("Data: %zu bytes -> %zu pages\n", data_size, data_pages);
    printf("Stack: %zu bytes -> %zu pages\n", stack_size, stack_pages);
    printf("Total required pages: %zu\n", total_pages);

    if (total_pages <= available_pages)
         printf("Result: The program fits in the address space.\n");
    else
         printf("Result: The program does NOT fit in the address space.\n");

    return 0;
}
