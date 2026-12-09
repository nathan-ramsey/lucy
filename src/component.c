#include <stdbool.h>
#include <stdlib.h>

#include <lucy/core.h>

#include "component.h"



mempool cmp_tmp_pool = MEMPOOL_INIT(sizeof(cmp_tmp));



mempool component_pool = MEMPOOL_INIT(sizeof(component));



void component_free_all()
{
	mp_free(&cmp_tmp_pool);
	mp_free(&component_pool);
}



void start_cmp(lucy_component cmp)
{
	if (dereft(type_of_cmp(cmp))->start == NULL) return;
	dereft(type_of_cmp(cmp))->start(cmp);
}



void update_cmp(lucy_component cmp)
{
	if (dereft(type_of_cmp(cmp))->update == NULL) return;
	dereft(type_of_cmp(cmp))->update(cmp);
}



void destroy_cmp(lucy_component cmp)
{
	if (dereft(type_of_cmp(cmp))->destroy != NULL)
		dereft(type_of_cmp(cmp))->destroy(cmp);
	free(derefc(cmp)->storage);
	mp_rm(&component_pool, cmp);
}



// Initializes a component instance.
static void init_cmp_inst(lucy_component cmp, lucy_component_type type)
{
	derefc(cmp)->type = type;
	derefc(cmp)->parent = lucy_NULL_ACTOR;
	derefc(cmp)->storage = malloc(dereft(type)->strg_size);
}



lucy_component cmp_new_instance(lucy_component_type type)
{
	lucy_component res = mp_add(&component_pool);
	init_cmp_inst(res, type);
	return res;
}



// Initializes a component template.
void init_cmp_tmp(
		lucy_component_type type,
		void (*start)(lucy_component),
		void (*update)(lucy_component),
		void (*destroy)(lucy_component),
		size_t strg_size
	)
{
	dereft(type)->start = start;
	dereft(type)->update = update;
	dereft(type)->destroy = destroy;
	dereft(type)->strg_size = strg_size;
}



lucy_component_type lucy_register_component(
		void (*start)(lucy_component),
		void (*update)(lucy_component),
		void (*destroy)(lucy_component),
		size_t storage_size
	)
{
	lucy_component_type res = mp_add(&cmp_tmp_pool);
	init_cmp_tmp(res, start, update, destroy, storage_size);
	return res;
}



void *lucy_storage(lucy_component component)
{
	if (component == lucy_NULL_COMPONENT) return NULL;
	return derefc(component)->storage;
}



lucy_actor lucy_parent_actor(lucy_component component)
{
	if (component == lucy_NULL_COMPONENT) return lucy_NULL_ACTOR;
	return derefc(component)->parent;
}
