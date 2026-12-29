#include <stdbool.h>
#include <stdlib.h>
#include <lucy/core.h>
#include "component.h"





mempool cmp_tmp_pool = MEMPOOL_INIT(sizeof(cmp_tmp));

mempool component_pool = MEMPOOL_INIT(sizeof(component));





// Initializes a component instance.
static void init_cmp_inst(lucy_component c, lucy_component_type t)
{
	component *_c = derefc(c);
	cmp_tmp *_t = dereft(t);

	void *s = NULL;
	if (_t->strg_size > 0)
		s = malloc(_t->strg_size);
	*_c = (component) {
		.type = t,
		.parent = (lucy_actor) { .null = 1 },
		.storage = s,
		.started = false
	};
}

// Initializes a component template.
static void init_cmp_tmp(
		lucy_component_type t,
		void (*start)(lucy_component),
		void (*update)(lucy_component),
		void (*destroy)(lucy_component),
		size_t strg_size
	)
{
	cmp_tmp *_t = dereft(t);
	*_t = (cmp_tmp) {
		.start = start,
		.update = update,
		.destroy = destroy,
		.strg_size = strg_size,
		.type = t
	};
}





void start_cmp(lucy_component c)
{
	if (c.null) return;

	component *_c = derefc(c);
	cmp_tmp *_t = dereft(_c->type);
	_c->started = true;
	if (_t->start == NULL) return;
	_t->start(c);
}

void update_cmp(lucy_component c)
{
	if (c.null) return;

	component *_c = derefc(c);
	cmp_tmp *_t = dereft(_c->type);
	if (!_c->started || _t->update == NULL) return;
	_t->update(c);
}

void destroy_cmp(lucy_component c)
{
	if (c.null) return;

	component *_c = derefc(c);
	cmp_tmp *_t = dereft(_c->type);
	if (!_c->started) return;

	if (_t->destroy != NULL) _t->destroy(c);
	_c = derefc(c);
	free(_c->storage);
	mp_rm(&component_pool, c.index);
}

lucy_component cmp_new_instance(lucy_component_type t)
{
	if (t.null) return (lucy_component) { .null = 1 };
	
	uint32_t g;
	uint32_t i = mp_add(&component_pool, &g);
	lucy_component res = (lucy_component) { .null = 0, .generation = g, .index = i };
	init_cmp_inst(res, t);
	return res;
}





lucy_component_type lucy_register_component(
		void (*start)(lucy_component),
		void (*update)(lucy_component),
		void (*destroy)(lucy_component),
		size_t storage_size
	)
{
	uint32_t g;
	uint32_t i = mp_add(&cmp_tmp_pool, &g);
	lucy_component_type res = (lucy_component_type) { .null = 0, .generation = g, .index = i };
	init_cmp_tmp(res, start, update, destroy, storage_size);
	return res;
}

void *lucy_storage(lucy_component c)
{
	return derefc(c)->storage;
}

lucy_actor lucy_parent_actor(lucy_component c)
{
	return derefc(c)->parent;
}
