#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include "mem_alloc.h"

//free block structure
typedef struct free_block {
    size_t size; // total size (including header)
    struct free_block *next;
} free_block_t;

//allocated block header
typedef struct alloc_header {
    size_t size; //total size (including header)
    unsigned int magic;
} alloc_header_t;

//make sure headers are the same size at compile time
_Static_assert(sizeof(alloc_header_t) == sizeof(free_block_t), "alloc and free headers must be same size");

// globals
static void *heap_start = NULL;
static size_t heap_size = 0;
static free_block_t *free_list = NULL;
static int initialized = 0;

#define MAGIC 0x12345678 //magic number

int init(int size) {
    if (initialized) {
        return 0; //already initialized
    }
    if (size <= 0) {
        return -1; //invalid size
    }

    //get page size and round up
    int pagesize = getpagesize();
    size_t total = ((size + pagesize - 1) / pagesize) * pagesize;
 
    //get memory from OS
    void *ptr = mmap(NULL, total, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);
    if (ptr == MAP_FAILED) {
        return -1;
    }

    //heap info
    heap_start = ptr;
    heap_size = total;

    //create first free block
    free_list = (free_block_t *)heap_start;
    free_list->size = heap_size;
    free_list->next = NULL;

    //mark as initialized
    initialized = 1;
    return 1;
}

void* mem_allocate(int size) {
    //error checks
    if (!initialized) {
        return NULL;
    }
    if (size <= 0) {
        return NULL;
    }

    //make sure it is 8 byte alligned
    size_t aligned = (size + 7) & ~7;

    //total size needed including header
    size_t total = aligned + sizeof(alloc_header_t);

    free_block_t *prev = NULL;
    free_block_t *curr = free_list;

    //search using first fit
    while(curr) {
        if(curr->size >= total) {
            if (curr->size >= total + sizeof(free_block_t)) { //check if we need to split
                //create new free block
                free_block_t *new_free = (free_block_t *)((char *)curr + total);

                new_free->size = curr->size - total;
                new_free->next = curr->next;

                //update the free list
                if (prev == NULL) {
                    free_list = new_free;
                } else {
                    prev->next = new_free;
                }

                curr->size = total;
            } else { //no split
                //use entire block
                if (prev == NULL) {
                    free_list = curr->next;
                } else {
                    prev->next = curr->next;
                }
            }

            //update block
            alloc_header_t *header = (alloc_header_t *)curr;
            header->size = curr->size;
            header->magic = MAGIC;

            //return pointer
            return (void *)(header + 1);
        }

        prev = curr;
        curr = curr->next;
    }

    //no block found
    return NULL;

}

void mem_free(void *ptr) {
    //error checks
    if (ptr == NULL) {
        return;
    }

    if (!initialized) {
        return;
    }

    char *start = (char *)heap_start;
    char *end = start + heap_size;
    char *p = (char *)ptr;

    if (p < start + sizeof(alloc_header_t) || p >= end) {
        return;
    }

    alloc_header_t *header = (alloc_header_t *)ptr - 1;

    //check magic number
    if (header->magic != MAGIC) {
        return;
    }

    //turn this block back into a free-list node
    free_block_t *block = (free_block_t *)header;
    block->size = header->size;
    block->next = NULL;

    //clear magic so double free is easier to catch
    header->magic = 0;

    free_block_t *prev = NULL;
    free_block_t *curr = free_list;

    //find where to insert block so free list stays sorted by address
    while (curr != NULL && curr < block) {
        prev = curr;
        curr = curr->next;
    }

    //insert block between prev and curr
    block->next = curr;

    if (prev == NULL) {
        free_list = block;
    } else {
        prev->next = block;
    }

    //coalesce with next block if adjacent
    if (block->next != NULL &&
        (char *)block + block->size == (char *)block->next) {
        block->size += block->next->size;
        block->next = block->next->next;
    }

    //coalesce with previous block if adjacent
    if (prev != NULL &&
        (char *)prev + prev->size == (char *)block) {
        prev->size += block->size;
        prev->next = block->next;
    }
}

void print_free_list() {
    free_block_t *curr = free_list;
    int count = 0;

    while (curr != NULL && count < 500) {
        printf("--------------\n");

        //print address as offset from heap start
        printf("Addr: %zu\n", (size_t)((char *)curr - (char *)heap_start));

        //print next pointer as offset (or 0 if NULL)
        if (curr->next == NULL) {
            printf("Next: 0\n");
        } else {
            printf("Next: %zu\n", (size_t)((char *)curr->next - (char *)heap_start));
        }

        printf("Size: %zu\n", curr->size);
        printf("--------------\n");

        curr = curr->next;
        count++;
    }
}