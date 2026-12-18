#include <stdio.h>
#include <lucy/core.h>
#include <lucy/graphics.h>



// A simple (and bad, LOL) sprite renderer component.
void sr_start(lucy_component this)
{
	lucy_texture txt = lucy_load_texture("assets/spaghetti.png");
	lucy_sprite sprite = lucy_new_sprite(txt);
	*((lucy_sprite *) lucy_storage(this)) = sprite;
	lucy_sprite_warm(sprite);
}



int main()
{
	// Create a sprite renderer component.
	lucy_component_type sr = lucy_register_component(&sr_start, NULL, NULL, sizeof(lucy_sprite));
	// Add it to a new actor.
	lucy_actor lucy = lucy_new_actor();
	lucy_add_component(lucy, sr);
	// Add Lucy to her house.
	lucy_scene house = lucy_new_scene();
	lucy_add_actor(house, lucy);
	// Run the engine.
	lucy_load_scene(house);
	// We can now draw Lucy eating spaghetti.
	lucy_start();

	return 0;
}
