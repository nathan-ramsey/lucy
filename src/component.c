#include <stdbool.h>
#include <stdlib.h>

#include <lucy/core.h>

#include "component.h"



cmp_tmp *cmp_tmp_pool = NULL;

unsigned int cmp_tmp_used = 0;

unsigned int cmp_tmp_alloc = 0;



component *component_pool = NULL;

unsigned int component_used = 0;

unsigned int component_alloc = 0;

lucy_component cmp_first_free = lucy_NULL_COMPONENT;



void start_cmp(lucy_component cmp)
{
	if (dereft(type_of_cmp(cmp))->start == NULL) return;
	dereft(type_of_cmp(cmp))->start(cmp);
}



void update_cmp(lucy_component cmp)
{
	if (dereft(type_of_cmp(cmp))->update == NULL) return;
	dereft(type_of_cmp(cmp))->start(cmp);
}



void destroy_cmp(lucy_component cmp)
{
	if (dereft(type_of_cmp(cmp))->destroy != NULL)
		dereft(type_of_cmp(cmp))->destroy(cmp);
	free(derefc(cmp)->storage);
	derefc(cmp)->deleted = true;
	derefc(cmp)->next_free = cmp_first_free;
	cmp_first_free = cmp;
}



// Initializes a component instance.
static void init_cmp_inst(unsigned int i, lucy_component_type type)
{
	component_pool[i].type = type;
	component_pool[i].parent = lucy_NULL_ACTOR;
	component_pool[i].storage = malloc(dereft(type)->strg_size);
	component_pool[i].next_free = lucy_NULL_COMPONENT;
	component_pool[i].deleted = false;
}



lucy_component cmp_new_instance(lucy_component_type type)
{
	lucy_component res;
	if (cmp_first_free == lucy_NULL_COMPONENT)
	{
		res = component_used + FIRST_CMP;
		component_used++;

		if (component_used > component_alloc)
		{
			if (component_alloc == 0) component_alloc = component_used;
			else component_alloc *= 2;

			component *tmp = realloc(component_pool, component_alloc * sizeof(component));
			component_pool = tmp;
			// TODO: handle realloc failure
		}
	}
	else
	{
		res = cmp_first_free;
		cmp_first_free = derefc(res)->next_free;
	}

	init_cmp_inst(res - FIRST_CMP, type);
	return res;
}



// Initializes a component template.
void init_cmp_tmp(
		unsigned int i,
		void (*start)(lucy_component),
		void (*update)(lucy_component),
		void (*destroy)(lucy_component),
		size_t strg_size
	)
{
	cmp_tmp_pool[i].start = start;
	cmp_tmp_pool[i].update = update;
	cmp_tmp_pool[i].destroy = destroy;
	cmp_tmp_pool[i].strg_size = strg_size;
}



lucy_component_type lucy_register_component(
		void (*start)(lucy_component),
		void (*update)(lucy_component),
		void (*destroy)(lucy_component),
		size_t storage_size
	)
{
	lucy_component_type res = cmp_tmp_used + FIRST_CMP;

	cmp_tmp_used++;
	if (cmp_tmp_used > cmp_tmp_alloc)
	{
		cmp_tmp_alloc *= 2;
		cmp_tmp *tmp = realloc(cmp_tmp_pool, cmp_tmp_alloc * sizeof(cmp_tmp));
		cmp_tmp_pool = tmp;
	}

	init_cmp_tmp(res - FIRST_CMP, start, update, destroy, storage_size);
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
