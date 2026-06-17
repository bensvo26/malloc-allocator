#ifndef MEMALLOC_H
#define MEMALLOC_H

int init(int size);

void* mem_allocate(int size);

void mem_free(void *ptr);

void print_free_list();

#endif