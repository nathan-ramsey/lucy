#include <stdbool.h>
#include <stdlib.h>
#include <lucy/core.h>
#include "component.h"





mempool cmp_tmp_pool = MEMPOOL_INIT(sizeof(cmp_tmp));

mempool component_pool = MEMPOOL_INIT(sizeof(component));





// Initializes a component instance.
static void init_cmp_inst(lucy_component cmp, lucy_component_type type)
{
	component *_cmp = derefc(_cmp);
	cmp_tmp *_type = dereft(_type);

	void *s = NULL;
	if (_type->strg_size > 0)
		s = malloc(_type->strg_size);
	*_cmp = (component) {
		.type = type,
		.parent = (lucy_actor) { .null = 1 },
		.storage = s,
		.started = false
	};
}

// Initializes a component template.
static void init_cmp_tmp(
		lucy_component_type type,
		void (*start)(lucy_component),
		void (*update)(lucy_component),
		void (*destroy)(lucy_component),
		size_t strg_size
	)
{
	cmp_tmp *_type = dereft(type);
	*_type = (cmp_tmp) {
		.start = start,
		.update = update,
		.destroy = destroy,
		.strg_size = strg_size,
		.type = type
	};
}





void start_cmp(lucy_component cmp)
{
	component *_cmp = derefc(cmp);
	cmp_tmp *_type = dereft(_cmp->type);
	if (_type->start == NULL) return;
	_type->start(cmp);
	_cmp->started = true;
}

void update_cmp(lucy_component cmp)
{
	component *_cmp = derefc(cmp);
	cmp_tmp *_type = dereft(_cmp->type);
	if (!_cmp->started || _type->update == NULL) return;
	_type->update(cmp);
}

void destroy_cmp(lucy_component cmp)
{
	component *_cmp = derefc(cmp);
	cmp_tmp *_type = dereft(_cmp->type);
	if (!_cmp->started || _type->destroy == NULL) return;

	_type->destroy(cmp);
	free(_cmp->storage);
	mp_rm(&component_pool, cmp);
}

lucy_component cmp_new_instance(lucy_component_type type)
{
	if (type.null) return (lucy_component) { .null = 1 };

	lucy_component res = mp_add(&component_pool);
	init_cmp_inst(res, type);
	return res;
}





lucy_component_type lucy_register_component(
		void (*start)(lucy_component),
		void (*update)(lucy_component),
		void (*destroy)(lucy_component),
		size_t storage_size
	)
{
	lucy_component_type res = (lucy_component_type) {
		.null = 0,
		.generation = 0,
		.index = mp_add(&cmp_tmp_pool)
	};
	init_cmp_tmp(res, start, update, destroy, storage_size);
	return res;
}

void *lucy_storage(lucy_component component)
{
	return derefc(component)->storage;
}

lucy_actor lucy_parent_actor(lucy_component component)
{
	return derefc(component)->parent;
}
