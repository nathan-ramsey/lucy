#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <lucy/core.h>
#include "actor.h"
#include "component.h"
#include "mempool.h"
#include "scene.h"





// Initial value for the scene iterator.
#define DEFAULT_ITERATOR { { 1, 0, 0 }, 0 }





struct _lucy_scene_iterator
{
	// Scene that the iterator is iterating over.
	lucy_scene s;
	// Index in the actor list.
	uint32_t i : 20;
};





// The current scene iterator.
// (lifetime = duration of start/update/destroy function, so we only need space for one).
static lucy_scene_iterator iterator = DEFAULT_ITERATOR;





mempool scene_pool = MEMPOOL_INIT(sizeof(scene));





// Initializes a new scene with default values.
void init_scene(lucy_scene s)
{
	scene *_s = derefs(s);
	*_s = (scene) {
		.actors = MEMPOOL_INIT(sizeof(lucy_actor)),
		.started = false
	};
}





void start_scene(lucy_scene s)
{
	scene *_s = derefs(s);
	_s->started = true;
	for (uint32_t i = 0; i < _s->actors.count; i++)
		if (!mp_mtdt(&_s->actors, i)->del)
		{
			lucy_actor a = *((lucy_actor *) mp_get(&_s->actors, i));
			if (a.null || derefa(a)->started) continue;
			start_actor(a);
			_s = derefs(s);
		}
}

void update_scene(lucy_scene s)
{
	scene *_s = derefs(s);
	for (uint32_t i = 0; i < _s->actors.count; i++)
		if (!mp_mtdt(&_s->actors, i)->del)
		{
			lucy_actor a = *((lucy_actor *) mp_get(&_s->actors, i));
			update_actor(a);
			_s = derefs(s);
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

void lucy_destroy_scene(lucy_scene s)
{
	if (s.null) return;
	
	scene *_s = derefs(s);
	for (uint32_t i = 0; i < _s->actors.count; i++)
		if (!mp_mtdt(&_s->actors, i)->del)
		{
			lucy_actor a = *((lucy_actor *) mp_get(&_s->actors, i));
			destroy_actor(a);
			_s = derefs(s);
		}
	mp_free(&_s->actors);

	mp_rm(&scene_pool, s.index);
}

lucy_scene lucy_copy_scene(lucy_scene original)
{
	if (original.null) return (lucy_scene) { .null = 1 };

	lucy_scene copy = lucy_new_scene();
	scene *_original = derefs(original);
	for (uint32_t i = 0; i < _original->actors.count; i++)
		if (!mp_mtdt(&_original->actors, i)->del)
		{
			lucy_actor a_copy = lucy_copy_actor(*((lucy_actor *) mp_get(&_original->actors, i)));
			lucy_attach_actor(copy, a_copy);
		}

	return copy;
}

void lucy_attach_actor(lucy_scene s, lucy_actor a)
{
	if (s.null || a.null) return;
	actor *_a = derefa(a);
	if (!_a->parent.null) return;

	scene *_s = derefs(s);
	uint32_t i = mp_add(&_s->actors, NULL);
	mp_put(&_s->actors, &a, i);

	if (_s->started && !_a->started) start_actor(a);
	_a = derefa(a);
	_a->parent = s;
}

void lucy_detatch_actor(lucy_actor a)
{
	if (a.null) return;
	actor *_a = derefa(a);
	if (_a->parent.null) return;

	scene *_parent = derefs(_a->parent);
	for (uint32_t i = 0; i < _parent->actors.count; i++)
	{
		if (!mp_mtdt(&_parent->actors, i)->del)
		{
			lucy_actor curr = *((lucy_actor *) mp_get(&_parent->actors, i));
			if (!curr.null && curr.index == a.index && curr.generation == a.generation)
			{
				mp_rm(&_parent->actors, i);
				_a->parent = (lucy_scene) { .null = 1 };
				return;
			}
		}
	}
}

void lucy_new_scene_iterator(lucy_scene s)
{
	iterator = (lucy_scene_iterator) {
		.s = s,
		.i = 0
	};
	
	if (s.null || derefs(s)->actors.count == 0) return;
	scene *_s = derefs(s);
	lucy_actor a = *((lucy_actor *) mp_get(&_s->actors, iterator.i));
	while (mp_mtdt(&_s->actors, iterator.i)->del || a.null)
		iterator.i++;
}

void lucy_scene_iterator_next()
{
	if (iterator.s.null) return;
	
	scene *_s = derefs(iterator.s);
	uint32_t j = iterator.i;
	lucy_actor a;
	do
	{
		if (++j >= _s->actors.count) return;
		a = *((lucy_actor *) mp_get(&_s->actors, j));
	}
	while (mp_mtdt(&_s->actors, j)->del || a.null);
	if (j < _s->actors.count) iterator.i = j;
}

lucy_actor lucy_scene_iterator_get()
{
	if (iterator.s.null) return (lucy_actor) { .null = 1 };

	lucy_actor a = *((lucy_actor *) mp_get(&derefs(iterator.s)->actors, iterator.i));
	return a;
}

bool lucy_scene_iterator_boundary()
{
	if (iterator.s.null) return false;

	return iterator.i >= derefs(iterator.s)->actors.count;
}
