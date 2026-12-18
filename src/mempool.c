#include <stdlib.h>
#include <string.h>

#include "mempool.h"



mempool mp_new(size_t raw_block_size)
{
	return (mempool) MEMPOOL_INIT(raw_block_size);
}



int mp_add(mempool *m)
{
	int i;
	if (m->first_free < 0)
	{
		i = m->used / (m->raw_block_size + sizeof(mempool_mtdt));
		m->used += m->raw_block_size + sizeof(mempool_mtdt);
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

		mempool_mtdt *mtdt = mp_mtdt(m, i);
		mtdt->deleted = 0;
		mtdt->next_free = -1;
		m->count++;
	}
	else
	{
		i = m->first_free;
		mempool_mtdt *mtdt = mp_mtdt(m, i);
		m->first_free = mtdt->next_free;
		mtdt->deleted = 0;
		mtdt->next_free = -1;
	}
	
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
