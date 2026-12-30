#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <lucy/core.h>
#include "actor.h"
#include "component.h"
#include "mempool.h"





mempool actor_pool = MEMPOOL_INIT(sizeof(actor));





// Initializes an actor to its default value.
static void init_actor(lucy_actor a)
{
	actor *_a = derefa(a);

	for (uint8_t i = 0; i < MAX_CMPS; i++)
		_a->components[i] = (lucy_component) { .null = 1 };
	_a->parent = (lucy_scene) { .null = 1 };
	_a->position = lucy_vector2_ZERO;
	_a->started = false;
}





void start_actor(lucy_actor a)
{
	for (uint8_t i = 0; i < MAX_CMPS; i++)
	{
		actor *_a = derefa(a);
		if (!_a->components[i].null)
		{
			if (_a->started) continue;
			start_cmp(derefa(a)->components[i]);
		}
	}
	derefa(a)->started = true;
}

void update_actor(lucy_actor a)
{
	for (uint8_t i = 0; i < MAX_CMPS; i++)
		if (!derefa(a)->components[i].null)
			update_cmp(derefa(a)->components[i]);
}

void destroy_actor(lucy_actor a)
{
	lucy_detatch_actor(a);
	for (unsigned int i = 0; i < MAX_CMPS; i++)
		if (!derefa(a)->components[i].null)
			destroy_cmp(derefa(a)->components[i]);
	mp_rm(&actor_pool, a.index);
}

void destroy_all_actors()
{
	for (uint32_t i = 0; i < actor_pool.count; i++)
	{
		mempool_mtdt *mtdt = mp_mtdt(&actor_pool, i);
		if (!mtdt->del)
			destroy_actor((lucy_actor) { .null = 0, .generation = mtdt->gen, .index = i });
	}

	mp_free(&actor_pool);
}





lucy_actor lucy_new_actor()
{
	uint32_t g;
	uint32_t i = mp_add(&actor_pool, &g);
	lucy_actor res = (lucy_actor) { .null = 0, .generation = g, .index = i };
	init_actor(res);
	return res;
}

lucy_actor lucy_copy_actor(lucy_actor original)
{
	if (original.null) return (lucy_actor) { .null = 1 };
	
	lucy_actor copy = lucy_new_actor();
	actor *_original = derefa(original);
	actor *_copy = derefa(copy);
	for (uint32_t i = 0; i < MAX_CMPS; i++)
	{
		if (!_original->components[i].null)
		{
			lucy_component_type type = type_of_cmp(_original->components[i]);
			lucy_add_component(copy, type);
		}
	}
	_copy->parent = (lucy_scene) { .null = 1 };
	_copy->position = _original->position;
	
	return copy;
}

void lucy_destroy_actor(lucy_actor a)
{
	destroy_actor(a);
}

void lucy_add_component(lucy_actor a, lucy_component_type t)
{
	if (a.null || t.null) return;
	if (!lucy_get_component(a, t).null) return;
	
	actor *_a = derefa(a);
	for (uint32_t i = 0; i < MAX_CMPS; i++)
	{
		if (_a->components[i].null)
		{
			lucy_component c = cmp_new_instance(t);
			derefc(c)->parent = a;
			_a->components[i] = c;
			if (_a->started)
				start_cmp(c);
			return;
		}
	}
	// TODO: throw an error if out of component slots.
}

void lucy_remove_component(lucy_actor a, lucy_component_type t)
{
	if (a.null || t.null) return;
	
	actor *_a = derefa(a);
	for (uint32_t i = 0; i < MAX_CMPS; i++)
	{
		if (!_a->components[i].null && type_of_cmp(_a->components[i]).index == t.index
		    && type_of_cmp(_a->components[i]).generation == t.generation)
		{
			destroy_cmp(_a->components[i]);
			_a->components[i] = (lucy_component) { .null = 1 };
			return;
		}
	}
}

lucy_component lucy_get_component(lucy_actor a, lucy_component_type t)
{
	if (a.null || t.null) return (lucy_component) { .null = 1 };
	
	actor *_a = derefa(a);
	for (uint32_t i = 0; i < MAX_CMPS; i++)
		if (!_a->components[i].null && type_of_cmp(_a->components[i]).index == t.index
		    && type_of_cmp(_a->components[i]).generation == t.generation)
			return _a->components[i];
	return (lucy_component) { .null = 1 };
}

lucy_scene lucy_parent_scene(lucy_actor a)
{
	if (a.null) return (lucy_scene) { .null = 1 };
	return derefa(a)->parent;
}

lucy_vector2 lucy_actor_get_position(lucy_actor a)
{
	return derefa(a)->position;
}

void lucy_actor_set_position(lucy_actor a, lucy_vector2 pos)
{
	derefa(a)->position = pos;
}

void lucy_actor_transform(lucy_actor a, float m, lucy_vector2 b)
{
	actor *_a = derefa(a);
	lucy_vector2 pos = _a->position;
	_a->position = lucy_vector2_add(lucy_vector2_scalar(pos, m), b);
}
