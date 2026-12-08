#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "mempool.h"



// Helper function to set element metadata.
static void set_metadata(mempool *m, int i, int del, int nf)
{
	if (i < 0) return;
	mempool_metadata *addr = (mempool_metadata *) (
			(char *) m->mem
			+ i * (m->raw_block_size + MEMPOOL_METADATA_SIZE)
			+ m->raw_block_size
		);
	*addr = (mempool_metadata) {
		.deleted = (del == 0) ? 0 : 1,
		.next_free = nf
	};
}



// Helper function to get element metadata. Returns deleted flag, copies next_free bits to nf.
static int get_metadata(mempool *m, int i, int *nf)
{
	if (i < 0) return -1;
	mempool_metadata *addr = (mempool_metadata *) (
			(char *) m->mem
			+ i * (m->raw_block_size + MEMPOOL_METADATA_SIZE)
			+ m->raw_block_size
		);
	if (nf != NULL) *nf = addr->next_free;
	return addr->deleted;
}



mempool mp_new(size_t raw_block_size)
{
	return (mempool) MEMPOOL_INIT(raw_block_size);
}



int mp_add(mempool *m)
{
	int i;
	if (m->first_free < 0)
	{
		i = m->used / (m->raw_block_size + MEMPOOL_METADATA_SIZE);
		m->used += m->raw_block_size + MEMPOOL_METADATA_SIZE;
		if (m->used > m->alloc)
		{
			if (m->alloc <= 0)
				m->alloc = m->used;
			else
				m->alloc *= 2;

			void *tmp = realloc(m->mem, m->alloc);
			m->mem = tmp;
			// TODO: handle realloc failure
		}

		set_metadata(m, i, 0, 0);
	}
	else
	{
		i = m->first_free;
		get_metadata(m, i, &m->first_free);
		set_metadata(m, i, 0, 0);
	}
	
	m->count++;
	return i;
}



void mp_put(mempool *m, void *src, int i)
{
	memcpy(mp_get(m, i), src, m->raw_block_size);
}



void mp_rm(mempool *m, int i)
{
	set_metadata(m, i, 1, m->first_free);
	m->first_free = i;
}



void mp_free(mempool *m)
{
	free(m->mem);
	*m = mp_new(m->raw_block_size);
}
