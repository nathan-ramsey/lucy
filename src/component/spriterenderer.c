#include <lucy/core.h>
#include <lucy/graphics.h>
#include "../engine.h"
#include "../sprite.h"
#include "../texture.h"





// Default component type.
#define DEFAULT_ID { .null = 1, .generation = 0, .index = 0 }





// lucy_spriterenderer data struct.
struct _data
{
	// Handle to the texture.
	lucy_texture texture;
	// Handle to the sprite.
	lucy_sprite sprite;
	// Handle to the sprite in cache.
	cached_sprite cached;
};





// Component ID.
static lucy_component_type id = DEFAULT_ID;





// Initializes lucy_spriterenderer.
static void start(lucy_component this)
{
	struct _data *data = (struct _data *) lucy_storage(this);
	data->texture = (lucy_texture) { .null = 1 };
	data->sprite = (lucy_sprite) { .null = 1 };
	data->cached = (cached_sprite) { .null = 1 };
}

// Updates lucy_spriterenderer.
static void update(lucy_component this)
{
	struct _data *data = (struct _data *) lucy_storage(this);

	if (data->sprite.null || cached_sprite_present(data->cached)) return;
	
	lucy_scene s = lucy_parent_scene(lucy_parent_actor(this));
	if (s.null) return;
	if (!current_scene.null && s.generation == current_scene.generation
	    && s.index == current_scene.index)
	{
		data->cached = cache_sprite(data->sprite);
	}
}

// Cleans up lucy_spriterenderer.
static void destroy(lucy_component this)
{
	struct _data *data = (struct _data *) lucy_storage(this);
	if (!data->cached.null)
		evict_sprite(data->cached);
	lucy_destroy_sprite(data->sprite);
}





lucy_component_type lucy_spriterenderer()
{
	if (id.null)
	{
		id = lucy_register_component(
				&start,
				&update,
				&destroy,
				sizeof(struct _data)
			);
	}
	return id;
}

void lucy_spriterenderer_texture(lucy_actor a, const char *filepath)
{
	lucy_component c = lucy_get_component(a, id);
	if (c.null) return;

	struct _data *data = (struct _data *) lucy_storage(c);
	
	evict_sprite(data->cached);
	lucy_destroy_sprite(data->sprite);
	
	lucy_texture x = lucy_load_texture(filepath);
	if (x.null)
	{
		data->sprite = (lucy_sprite) { .null = 1 };
		return;
	}

	data->sprite = lucy_new_sprite(x);
	derefp(data->sprite)->parent = a;

	data->cached = cache_sprite(data->sprite);
}

void lucy_spriterenderer_source(lucy_actor a, lucy_rectangle source)
{
	lucy_component c = lucy_get_component(a, id);
	if (c.null) return;

	struct _data *data = (struct _data *) lucy_storage(c);
	if (data->cached.null) return;
	sprite *_p = cached_sprite_modify(data->cached);
	_p->source = source;
}

void lucy_spriterenderer_dest(lucy_actor a, lucy_rectangle dest)
{
	lucy_component c = lucy_get_component(a, id);
	if (c.null) return;

	struct _data *data = (struct _data *) lucy_storage(c);
	if (data->cached.null) return;
	sprite *_p = cached_sprite_modify(data->cached);
	_p->dest = dest;
}
