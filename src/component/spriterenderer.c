#include <lucy/core.h>
#include <lucy/graphics.h>
#include "../sprite.h"
#include "../texture.h"





// lucy_spriterenderer data struct.
struct __data
{
	// Handle to the texture.
	lucy_texture texture;
	// Handle to the sprite.
	lucy_sprite sprite;
	// Handle to the renderable.
	int renderable;
};





// Component ID.
lucy_component_type id = lucy_NULL_COMPONENT_TYPE;





// Initializes lucy_spriterenderer.
static void start(lucy_component this)
{
	struct __data *data = (struct __data *) lucy_storage(this);
	data->texture = lucy_NULL_TEXTURE;
	data->sprite = lucy_NULL_SPRITE;
	data->renderable = -1;
}

// Cleans up lucy_spriterenderer.
static void destroy(lucy_component this)
{
	struct __data *data = (struct __data *) lucy_storage(this);
	renderable_cool(data->renderable);
	lucy_destroy_sprite(data->sprite);
}





lucy_component_type lucy_spriterenderer()
{
	if (id == lucy_NULL_COMPONENT_TYPE)
	{
		id = lucy_register_component(
				&start,
				NULL,
				&destroy,
				sizeof(struct __data)
			);
	}
	return id;
}

void lucy_spriterenderer_texture(lucy_actor actor, const char *filepath)
{
	lucy_component cmp = lucy_get_component(actor, id);
	if (cmp < 0) return;

	struct __data *data = (struct __data *) lucy_storage(cmp);
	
	if (data->sprite >= 0) lucy_destroy_sprite(data->sprite);
	if (data->renderable >= 0) renderable_cool(data->renderable);
	
	lucy_texture t = lucy_load_texture(filepath);
	data->sprite = lucy_new_sprite(t);
	derefp(data->sprite)->parent = actor;

	data->renderable = renderable_warm(data->sprite);
}

void lucy_spriterenderer_source(lucy_actor actor, lucy_rectangle source)
{
	lucy_component cmp = lucy_get_component(actor, id);
	if (cmp < 0) return;

	struct __data *data = (struct __data *) lucy_storage(cmp);
	if (data->renderable < 0) return;
	renderable *r = renderable_modify(data->renderable);
	r->sprite.source = source;
}

void lucy_spriterenderer_dest(lucy_actor actor, lucy_rectangle dest)
{
	lucy_component cmp = lucy_get_component(actor, id);
	if (cmp < 0) return;

	struct __data *data = (struct __data *) lucy_storage(cmp);
	if (data->renderable < 0) return;
	renderable *r = renderable_modify(data->renderable);
	r->sprite.dest = dest;
}
