#include <stdio.h>
#include "mem_alloc.h"

int main() {
    printf("=== test start ===\n");

    //init test
    int rc = init(4096);
    printf("init(4096) = %d\n", rc);

    //second init should return 0
    rc = init(4096);
    printf("second init(4096) = %d\n", rc);

    //basic allocations
    void *a = mem_allocate(100);
    void *b = mem_allocate(200);
    void *c = mem_allocate(300);

    printf("a = %p\n", a);
    printf("b = %p\n", b);
    printf("c = %p\n", c);

    printf("\nfree list after 3 allocations:\n");
    print_free_list();

    //free middle block first
    printf("\nfreeing b\n");
    mem_free(b);
    print_free_list();

    //free first block
    printf("\nfreeing a\n");
    mem_free(a);
    print_free_list();

    //free last block
    printf("\nfreeing c\n");
    mem_free(c);
    print_free_list();

    //allocate again after coalescing
    printf("\nallocating d = mem_allocate(500)\n");
    void *d = mem_allocate(500);
    printf("d = %p\n", d);
    print_free_list();

    //free d
    printf("\nfreeing d\n");
    mem_free(d);
    print_free_list();

    //edge cases
    printf("\nedge cases:\n");
    void *bad1 = mem_allocate(0); //should return NULL
    printf("mem_allocate(0) = %p\n", bad1);

    void *bad2 = mem_allocate(-5); //should return NULL
    printf("mem_allocate(-5) = %p\n", bad2);

    printf("mem_free(NULL)\n");
    mem_free(NULL); //should do nothing

    //test 1: allocate half heap, free, reallocate
    printf("\nhalf-heap test:\n");
    void *half = mem_allocate(2048);
    printf("half = %p (should not be NULL)\n", half);
    mem_free(half);
    void *half2 = mem_allocate(2048); //should succeed after free
    printf("half2 after free = %p (should not be NULL)\n", half2);
    mem_free(half2);

    //fragmentation test: allocate 10 blocks, free every other one, then free the rest
    printf("\nfragmentation test:\n");
    void *frags[10];
    for (int i = 0; i < 10; i++) {
        frags[i] = mem_allocate(64);
    }

    for (int i = 0; i < 10; i += 2) {
        mem_free(frags[i]); //free even blocks, leaving gaps
    }

    printf("free list after freeing every other block:\n");
    print_free_list();

    for (int i = 1; i < 10; i += 2) {
        mem_free(frags[i]); //free odd blocks, should fully free
    }

    printf("free list after freeing remaining blocks (should be 1 entry):\n");
    print_free_list();

    //double free test
    printf("\ndouble free test (should not crash):\n");
    void *x = mem_allocate(64);
    mem_free(x);
    mem_free(x); //second free should nothing
    printf("survived double free\n");

    //fill heap with repeated allocations
    printf("\nallocating small blocks until NULL:\n");
    void *blocks[100];
    int count = 0;

    while (count < 100) {
        blocks[count] = mem_allocate(128);
        if (blocks[count] == NULL) {
            break;
        }
        printf("blocks[%d] = %p\n", count, blocks[count]);
        count++;
    }

    printf("allocated %d blocks of size 128 before NULL\n", count);

    printf("\nfree list after filling heap:\n");
    print_free_list();

    //free all small blocks
    printf("\nfreeing all small blocks:\n");
    for (int i = 0; i < count; i++) {
        mem_free(blocks[i]);
    }

    printf("free list after freeing all (should be 1 entry):\n");
    print_free_list();

    printf("=== test end ===\n");
    return 0;
}