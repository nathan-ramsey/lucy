#include <stdbool.h>
#include <stdlib.h>

#include <lucy/core.h>

#include "actor.h"
#include "component.h"



actor *actor_pool = NULL;

unsigned int actor_used = 0;

unsigned int actor_alloc = 0;

lucy_actor actor_first_free = lucy_NULL_ACTOR;



void start_actor(lucy_actor actor)
{
	for (unsigned int i = 0; i < MAX_CMPS; i++)
		if (derefa(actor)->components[i] != lucy_NULL_COMPONENT)
			start_cmp(derefa(actor)->components[i]);
}



void update_actor(lucy_actor actor)
{
	for (unsigned int i = 0; i < MAX_CMPS; i++)
		if (derefa(actor)->components[i] != lucy_NULL_COMPONENT)
			update_cmp(derefa(actor)->components[i]);
}



void destroy_actor(lucy_actor actor)
{
	for (unsigned int i = 0; i < MAX_CMPS; i++)
		if (derefa(actor)->components[i] != lucy_NULL_COMPONENT)
			destroy_cmp(derefa(actor)->components[i]);
	derefa(actor)->deleted = true;
	derefa(actor)->next_free = actor_first_free;
	actor_first_free = actor;
}



// Initializes an actor to its default value.
static void init_actor(unsigned int i)
{
	for (unsigned int j = 0; j < MAX_CMPS; j++)
		actor_pool[i].components[j] = lucy_NULL_COMPONENT;
	actor_pool[i].parent = lucy_NULL_SCENE;
	actor_pool[i].next_free = lucy_NULL_ACTOR;
	actor_pool[i].deleted = false;
}



lucy_actor lucy_new_actor()
{
	lucy_actor res;
	if (actor_first_free == lucy_NULL_ACTOR)
	{
		res = actor_used + FIRST_ACT;
		actor_used++;

		if (actor_used > actor_alloc)
		{
			if (actor_alloc == 0) actor_alloc = actor_used;
			else actor_alloc *= 2;

			actor *tmp = realloc(actor_pool, actor_alloc * sizeof(actor));
			actor_pool = tmp;
			// TODO: handle realloc failure
		}
	}
	else
	{
		res = actor_first_free;
		actor_first_free = derefa(res)->next_free;
	}

	init_actor(res - FIRST_ACT);
	return res;
}



lucy_actor lucy_copy_actor(lucy_actor original)
{
	if (original == lucy_NULL_ACTOR) return lucy_NULL_ACTOR;

	lucy_actor copy = lucy_new_actor();
	for (unsigned int i = 0; i < MAX_CMPS; i++)
	{
		if (derefa(original)->components[i] != lucy_NULL_COMPONENT)
		{
			lucy_component_type type = type_of_cmp(derefa(original)->components[i]);
			derefa(copy)->components[i] = cmp_new_instance(type);
		}
	}
	derefa(copy)->parent = derefa(original)->parent;
	
	return copy;
}



void lucy_add_component(lucy_actor actor, lucy_component_type type)
{
	if (actor == lucy_NULL_ACTOR || type == lucy_NULL_COMPONENT_TYPE) return;
	if (lucy_get_component(actor, type) != lucy_NULL_COMPONENT) return;

	for (unsigned int i = 0; i < MAX_CMPS; i++)
	{
		if (derefa(actor)->components[i] == lucy_NULL_COMPONENT)
		{
			lucy_component cmp = cmp_new_instance(type);
			derefc(cmp)->parent = actor;
			derefa(actor)->components[i] = cmp;
			start_cmp(cmp);
			return;
		}
	}
	// TODO: throw an error if out of component slots.
}



void lucy_remove_component(lucy_actor actor, lucy_component_type type)
{
	if (actor == lucy_NULL_ACTOR || type == lucy_NULL_COMPONENT_TYPE) return;

	for (unsigned int i = 0; i < MAX_CMPS; i++)
	{
		if (type_of_cmp(derefa(actor)->components[i]) == type)
		{
			destroy_cmp(derefa(actor)->components[i]);
			derefa(actor)->components[i] = lucy_NULL_COMPONENT;
			return;
		}
	}
}



lucy_component lucy_get_component(lucy_actor actor, lucy_component_type type)
{
	if (actor == lucy_NULL_ACTOR || type == lucy_NULL_COMPONENT_TYPE) return lucy_NULL_COMPONENT;

	for (unsigned int i = 0; i < MAX_CMPS; i++)
		if (type_of_cmp(derefa(actor)->components[i]) == type)
			return derefa(actor)->components[i];
	return lucy_NULL_COMPONENT;
}



lucy_scene lucy_parent_scene(lucy_actor actor)
{
	if (actor == lucy_NULL_ACTOR) return lucy_NULL_SCENE;
	return derefa(actor)->parent;
}	
