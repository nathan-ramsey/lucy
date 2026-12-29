#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <lucy/core.h>
#include "actor.h"
#include "component.h"
#include "mempool.h"
#include "scene.h"





mempool scene_pool = MEMPOOL_INIT(sizeof(scene));





// Initializes a new scene with default values.
void init_scene(lucy_scene scene)
{
	scene *_scene = derefs(scene);
	*_scene = (lucy_scene) {
		.actors = MEMPOOL_INIT(sizeof(lucy_actor)),
		.started = false
	};
}





void start_scene(lucy_scene scene)
{
	scene *_scene = derefs(scene);
	_scene->started = true;
	for (uint32_t i = 0; i < _scene->actors.count; i++)
		if (!mp_mtdt(&_scene->actors, i)->del)
		{
			lucy_actor actor = *((lucy_actor *) mp_get(&_scene->actors, i));
			start_actor(actor);
		}
}

void update_scene(lucy_scene scene)
{
	scene *_scene = derefs(scene);
	for (uint32_t i = 0; i < _scene->actors.count; i++)
		if (!mp_mtdt(&_scene->actors, i)->del)
		{
			lucy_actor actor = *((lucy_actor *) mp_get(&_scene->actors, i));
			update_actor(actor);
		}
}

void destroy_all_scenes()
{
	for (uint32_t i = 0; i < scene_pool.count; i++)
		if (!mp_mtdt(&scene_pool, i)->del)
			lucy_destroy_scene((lucy_scene) { .null = 0, .generation = mp_mtdt(&scene_pool, i)->gen, .index = i });

	mp_free(&scene_pool);
}





lucy_scene lucy_new_scene()
{
	uint32_t g;
	uint32_t i = mp_add(&scene_pool, &g);
	lucy_scene res = (lucy_scene) { .null = 0, .generation = g, .index = i };
	init_scene(res);
	return res;
}

void lucy_destroy_scene(lucy_scene scene)
{
	if (scene.null) return;
	
	scene *_scene = derefs(scene);
	for (uint32_t i = 0; i < _scene->actors.count; i++)
		if (!mp_mtdt(&_scene->actors, i)->del)
		{
			lucy_actor actor = *((lucy_actor *) mp_get(&_scene->actors, i));
			destroy_actor(actor);
		}
	mp_free(&_scene->actors);

	mp_rm(&scene_pool, scene);
}

lucy_scene lucy_copy_scene(lucy_scene original)
{
	if (original.null) return (lucy_scene) { .null = 1 };

	lucy_scene copy = lucy_new_scene();
	scene *_original = derefs(original);
	scene *_copy = derefs(copy);
	for (uint32_t i = 0; i < _original->actors.count; i++)
		if (!mp_mtdt(&_scene->actors, i)->del)
		{
			lucy_actor actor_copy = lucy_copy_actor(*((lucy_actor *) mp_get(&_scene->actors, i)));
			lucy_attach_actor(copy, actor_copy);
		}

	return copy;
}

void lucy_attach_actor(lucy_scene scene, lucy_actor actor)
{
	if (scene.null || actor.null) return;

	scene *_scene = derefs(scene);
	uint32_t i = mp_add(&_scene->actors, NULL);
	mp_put(&_scene->actors, &actor, i);
}

void lucy_detatch_actor(lucy_actor actor)
{
	if (actor.null) return;
	actor *_actor = derefa(actor);
	if (_actor->parent.null) return;

	scene *_parent = derefs(_actor->parent);
	for (uint32_t i = 0; i < _parent->actors.count; i++)
	{
		if (!mp_mtdt(&_parent->actors, i)->del)
		{
			lucy_actor curr = *((lucy_actor *) mp_get(&_parent->actors, i));
			if (!curr.null && curr.generation == actor.generation)
			{
				mp_rm(&_parent->actors, i);
				_actor->parent = (lucy_scene) { .null = 1 };
				return;
			}
		}
	}
}
