#ifndef LUCY_SRC_MEMPOOL
#define LUCY_SRC_MEMPOOL





#include <stdlib.h>





// Default initialization for memory pools.
#define MEMPOOL_INIT(s) { NULL, s, 0, 0, -1, 0 }





/* 
 * Dynamically resizeable data structure that is designed to handle
 * many neighboring memory blocks with high spatial locality.
 * Maintains a free list in order to efficiently allocate memory
 * without unnecessary calls to realloc.
 */
typedef struct __mempool
{
	// Pointer to the memory block.
	void *mem;
	// Size of a single element, without metadata.
	size_t raw_block_size;
	// How much memory is used.
	size_t used;
	// How much memory is allocated.
	size_t alloc;
	// The first element in the free list.
	int first_free;
	// Number of elements in the memory pool (deleted or not).
	int count;
} mempool;

// Metadata bitfield for each element in a memory pool. Placed -after- each element.
typedef struct __mempool_mtdt
{
	unsigned int deleted : 1;
	signed int next_free : 32;
} mempool_mtdt;





// Returns a pointer to the given element in a memory pool.
static inline void *mp_get(mempool *m, int i)
{
	return (char *) m->mem + i * (m->raw_block_size + sizeof(mempool_mtdt));
}

// Returns an element's metadata.
static inline mempool_mtdt *mp_mtdt(mempool *m, int i)
{
	return (mempool_mtdt *) ((char *) mp_get(m, i) + m->raw_block_size);
}





// Creates a new memory pool.
mempool mp_new(size_t raw_block_size);

// Reserves a new element and returns its index.
int mp_add(mempool *m);

// Copies memory from the given location to the memory pool.
void mp_put(mempool *m, void *src, int i);

// Removes an element from a memory pool by its index.
void mp_rm(mempool *m, int i);

// Destroys a memory pool.
void mp_free(mempool *m);





#endif
