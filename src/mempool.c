#include <stdlib.h>
#include <string.h>
#include "mempool.h"





mempool mp_new(size_t raw_block_size)
{
	return (mempool) MEMPOOL_INIT(raw_block_size);
}

uint32_t mp_add(mempool *m, uint32_t *gen)
{
	uint32_t i;
	mempool_mtdt *mtdt;
	if (m->ff_null)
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

		mtdt = mp_mtdt(m, i);
		m->count++;

		mtdt = mp_mtdt(m, i);
		*mtdt = (mempool_mtdt) { .del = 0, .gen = 0, .nf_null = 1, .next_free = 0 };
	}
	else
	{
		i = m->first_free;
		mtdt = mp_mtdt(m, i);

		m->ff_null = mtdt->nf_null;
		m->first_free = mtdt->next_free;
		
		uint32_t g = mtdt->gen + 1;
		*mtdt = (mempool_mtdt) { .del = 0, .gen = g, .nf_null = 1, .next_free = 0 };
	}
	
	if (gen != NULL)
		*gen = mtdt->gen;
	return i;
}

void mp_put(mempool *m, void *src, uint32_t i)
{
	memcpy(mp_get(m, i), src, m->raw_block_size);
}

void mp_rm(mempool *m, uint32_t i)
{
	mempool_mtdt *mtdt = mp_mtdt(m, i);
	mtdt->del = 1;
	if (!m->ff_null)
	{
		mtdt->nf_null = 0;
		mtdt->next_free = m->first_free;
	}
	m->ff_null = 0;
	m->first_free = i;
}

void mp_free(mempool *m)
{
	free(m->mem);
	*m = mp_new(m->raw_block_size);
}
