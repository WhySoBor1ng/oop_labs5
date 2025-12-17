#ifndef ALLOCATOR_BLOCK_H
#define ALLOCATOR_BLOCK_H


typedef struct block_t
{
    void* ptr;
    size_t size;
} block_t;

#endif // ALLOCATOR_BLOCK_H
