#ifndef LUCY_SRC_MEMPOOL
#define LUCY_SRC_MEMPOOL





#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>





// Default initialization for memory pools.
#define MEMPOOL_INIT(s) { NULL, s, 0, 0, 1, 0, 0 }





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
	uint32_t ff_null : 1;
	uint32_t first_free : 20;
	// Number of elements in the memory pool (deleted or not).
	uint32_t count : 20;
} mempool;

// Metadata bitfield for each element in a memory pool. Placed -after- each element.
typedef struct __mempool_mtdt
{
	uint32_t del : 1;
	uint32_t gen : 11;
	uint32_t nf_null : 1;
	uint32_t next_free : 20;
} mempool_mtdt;





// Returns a pointer to the given element in a memory pool.
static inline void *mp_get(mempool *m, uint32_t i)
{
	return (char *) m->mem + i * (m->raw_block_size + sizeof(mempool_mtdt));
}

// Returns an element's metadata.
static inline mempool_mtdt *mp_mtdt(mempool *m, uint32_t i)
{
	return (mempool_mtdt *) ((char *) mp_get(m, i) + m->raw_block_size);
}

// Checks validity based on generation.
static inline bool mp_check(mempool *m, uint32_t i, uint32_t g)
{
	mempool_mtdt *mtdt = mp_mtdt(m, i);
	return i < m->count && mtdt->gen == g && mtdt->del == 0;
}





// Creates a new memory pool.
mempool mp_new(size_t raw_block_size);

// Reserves a new element, returns its index, and puts its generation in gen.
uint32_t mp_add(mempool *m, uint32_t *gen);

// Copies memory from the given location to the memory pool.
void mp_put(mempool *m, void *src, uint32_t i);

// Removes an element from a memory pool by its index.
void mp_rm(mempool *m, uint32_t i);

// Destroys a memory pool.
void mp_free(mempool *m);





#endif
