#include <stdbool.h>
#include <stdlib.h>

#include <lucy/core.h>

#include "actor.h"
#include "component.h"
#include "scene.h"



scene *scene_pool = NULL;

unsigned int scene_used = 0;

unsigned int scene_alloc = 0;

lucy_scene scene_first_free = lucy_NULL_SCENE;



void start_scene(lucy_scene scene)
{
	derefs(scene)->has_started = true;
	for (unsigned int i = 0; i < derefs(scene)->actors_used; i++)
		start_actor(derefs(scene)->actors[i]);
}



void update_scene(lucy_scene scene)
{
	for (unsigned int i = 0; i < derefs(scene)->actors_used; i++)
		update_actor(derefs(scene)->actors[i]);
}



// Initializes a new scene with default values.
void init_scene(unsigned int i)
{
	scene_pool[i].actors = NULL;
	scene_pool[i].actors_used = 0;
	scene_pool[i].actors_alloc = 0;
	scene_pool[i].next_free = lucy_NULL_SCENE;
	scene_pool[i].deleted = false;
	scene_pool[i].has_started = false;
}



lucy_scene lucy_new_scene()
{
	lucy_scene res;
	if (scene_first_free == lucy_NULL_SCENE)
	{
		res = scene_used + FIRST_SCENE;
		scene_used++;

		if (scene_used > scene_alloc)
		{
			if (scene_alloc == 0) scene_alloc = scene_used;
			else scene_alloc *= 2;

			scene *tmp = realloc(scene_pool, scene_alloc * sizeof(scene));
			scene_pool = tmp;
			// TODO: handle realloc failure
		}
	}
	else
	{
		res = scene_first_free;
		scene_first_free = derefs(res)->next_free;
	}

	init_scene(res - FIRST_SCENE);
	return res;
}



void lucy_destroy_scene(lucy_scene scene)
{
	if (scene == lucy_NULL_SCENE) return;

	for (unsigned int i = 0; i < derefs(scene)->actors_used; i++)
		if (derefs(scene)->actors[i] != lucy_NULL_ACTOR)
			destroy_actor(derefs(scene)->actors[i]);
	free(derefs(scene)->actors);

	derefs(scene)->deleted = true;
	derefs(scene)->next_free = scene_first_free;
	scene_first_free = scene;
}



lucy_scene lucy_copy_scene(lucy_scene original)
{
	if (original == lucy_NULL_SCENE) return lucy_NULL_SCENE;

	lucy_scene copy = lucy_new_scene();
	derefs(copy)->actors_used = derefs(original)->actors_used;
	derefs(copy)->actors_alloc = derefs(original)->actors_alloc;
	derefs(copy)->actors = malloc(derefs(copy)->actors_alloc * sizeof(lucy_actor));
	for (unsigned int i = 0; i < derefs(original)->actors_used; i++)
	{
		derefs(copy)->actors[i] = lucy_copy_actor(derefs(original)->actors[i]);
		derefa(derefs(copy)->actors[i])->parent = copy;
	}

	return copy;
}



void lucy_add_actor(lucy_scene scene, lucy_actor actor)
{
	if (scene == lucy_NULL_SCENE || actor == lucy_NULL_ACTOR) return;

	unsigned int i = derefs(scene)->actors_used;
	derefs(scene)->actors_used++;
	if (derefs(scene)->actors_used > derefs(scene)->actors_alloc)
	{
		if (derefs(scene)->actors_alloc == 0)
			derefs(scene)->actors_alloc = derefs(scene)->actors_used;
		else
			derefs(scene)->actors_alloc *= 2;

		lucy_actor *tmp = realloc(derefs(scene)->actors, derefs(scene)->actors_alloc * sizeof(lucy_actor));
		derefs(scene)->actors = tmp;
		// TODO: handle realloc failure
	}

	derefs(scene)->actors[i] = actor;
	derefa(actor)->parent = scene;
	if (derefs(scene)->has_started)
		start_actor(actor);
}



void lucy_remove_actor(lucy_actor actor)
{
	if (actor == lucy_NULL_ACTOR) return;

	lucy_scene scene = derefa(actor)->parent;
	if (scene == lucy_NULL_SCENE) return;
	if (derefs(scene)->actors_used == 0) return;

	unsigned int i = 0;
	for (; i < derefs(scene)->actors_used; i++)
		if (derefs(scene)->actors[i] == actor) break;
	if (i == derefs(scene)->actors_used) return;

	destroy_actor(derefs(scene)->actors[i]);

	if (i < derefs(scene)->actors_used - 1)
	{
		derefs(scene)->actors[i] = derefs(scene)->actors[derefs(scene)->actors_used - 1];
		derefs(scene)->actors[derefs(scene)->actors_used - 1] = lucy_NULL_ACTOR;
	}
	else
	{
		derefs(scene)->actors[i] = lucy_NULL_ACTOR;
	}

	derefs(scene)->actors_used--;
}
