#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <lucy/core.h>
#include "actor.h"
#include "component.h"
#include "mempool.h"





mempool actor_pool = MEMPOOL_INIT(sizeof(actor));





// Initializes an actor to its default value.
static void init_actor(lucy_actor actor)
{
	actor *_actor = derefa(actor);

	for (uint8_t i = 0; i < MAX_CMPS; i++)
		_actor->components[i] = (lucy_component) { .null = 1 };
	_actor->parent = (lucy_scene) { .null = 1 };
	_actor->position = lucy_vector2_ZERO;
	_actor->started = false;
}





void start_actor(lucy_actor actor)
{
	for (uint8_t i = 0; i < MAX_CMPS; i++)
		if (!derefa(actor)->components[i].null)
			start_cmp(derefa(actor)->components[i]);
	derefa(actor)->started = true;
}

void update_actor(lucy_actor actor)
{
	for (uint8_t i = 0; i < MAX_CMPS; i++)
		if (!derefa(actor)->components[i].null)
			update_cmp(derefa(actor)->components[i]);
}

void destroy_actor(lucy_actor actor)
{
	for (unsigned int i = 0; i < MAX_CMPS; i++)
		if (!derefa(actor)->components[i].null)
			destroy_cmp(derefa(actor)->components[i]);
	mp_rm(&actor_pool, actor);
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
	if (original.null) return (lucy_actor) { .null = 1 }; // TODO: throw an error (?)
	
	actor *_original = derefa(original);
	lucy_actor copy = lucy_new_actor();
	actor *_copy = derefa(copy);
	for (uint32_t i = 0; i < MAX_CMPS; i++)
	{
		if (!_original->components[i].null)
		{
			lucy_component_type type = type_of_cmp(_original->components[i]);
			lucy_add_component(copy, type);
		}
	}
	_copy->parent = _copy->parent;
	_copy->position = _copy->position;
	
	return copy;
}

void lucy_add_component(lucy_actor actor, lucy_component_type type)
{
	if (actor.null || type.null) return; // TODO: throw an error?
	if (!lucy_get_component(actor, type).null) return;
	
	actor *_actor = derefa(actor);
	for (uint32_t i = 0; i < MAX_CMPS; i++)
	{
		if (_actor->components[i].null)
		{
			lucy_component cmp = cmp_new_instance(type);
			derefc(cmp)->parent = actor;
			_actor->components[i] = cmp;
			if (_actor->started)
				start_cmp(cmp);
			return;
		}
	}
	// TODO: throw an error if out of component slots.
}

void lucy_remove_component(lucy_actor actor, lucy_component_type type)
{
	if (actor.null || type.null) return; // TODO: throw an error?
	
	actor *_actor = derefa(actor);
	for (uint32_t i = 0; i < MAX_CMPS; i++)
	{
		if (type_of_cmp(_actor->components[i]).index == type.index)
		{
			destroy_cmp(_actor->components[i]);
			_actor->components[i] = (lucy_component) { .null = 1 };
			return;
		}
	}
}

lucy_component lucy_get_component(lucy_actor actor, lucy_component_type type)
{
	if (actor.null || type.null) return (lucy_component) { .null = 1 };
	
	actor *_actor = derefa(actor);
	for (uint32_t i = 0; i < MAX_CMPS; i++)
		if (type_of_cmp(_actor->components[i]) == type)
			return _actor->components[i];
	return lucy_NULL_COMPONENT;
}

lucy_scene lucy_parent_scene(lucy_actor actor)
{
	if (actor.null) return (lucy_scene) { .null = 1 };
	return derefa(actor)->parent;
}

lucy_vector2 lucy_actor_get_position(lucy_actor actor)
{
	return derefa(actor)->position;
}

void lucy_actor_set_position(lucy_actor actor, lucy_vector2 pos)
{
	derefa(actor)->position = pos;
}

void lucy_actor_transform(lucy_actor actor, float m, lucy_vector2 b)
{
	actor *_actor = derefa(actor);
	lucy_vector2 pos = _actor->position;
	_actor->position = lucy_vector2_add(lucy_vector2_scalar(pos, m), b);
}
