#include <lucy/core.h>
#include <lucy/graphics.h>



void dog_init(lucy_component this)
{
	// Set the spriterenderer's texture.
	lucy_spriterenderer_texture(lucy_parent_actor(this), "assets/spaghetti.png");
	// Set source and destination rects for drawing.
	lucy_spriterenderer_source(
			lucy_parent_actor(this),
			(lucy_rectangle) {
				0.0f,
				0.0f,
				400.0f,
				400.0f
			}
		);
	lucy_spriterenderer_dest(
			lucy_parent_actor(this),
			(lucy_rectangle) {
				0.0f,
				0.0f,
				400.0f,
				400.0f
			}
		);
}

void dog_run(lucy_component this)
{
	// Make the picture move.
	lucy_actor parent = lucy_parent_actor(this);
	lucy_actor_transform(parent, 1.0f, lucy_vector2_X);
}



int main()
{
	// Add a sprite renderer component to a new actor.
	lucy_actor lucy = lucy_new_actor();
	lucy_add_component(lucy, lucy_spriterenderer());

	// Make a simple component that initializes the spriterenderer.
	lucy_component_type dog = lucy_register_component(&dog_init, &dog_run, NULL, 0);
	lucy_add_component(lucy, dog);

	// Add Lucy to her house.
	lucy_scene house = lucy_new_scene();
	lucy_add_actor(house, lucy);

	// Run the engine.
	lucy_load_scene(house);

	// We can now draw Lucy eating spaghetti.
	lucy_start();

	return 0;
}
