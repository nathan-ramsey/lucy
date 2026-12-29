#include <lucy/core.h>
#include <lucy/graphics.h>

/*
 * This is essentially the same start function as in spaghetti.c.
 */
void dog_start(lucy_component this)
{
	// We'll retrieve our parent early for easier reading later on.
	lucy_actor parent = lucy_parent_actor(this);

	// Tell our lucy_spriterenderer where to find the texture we want.
	lucy_spriterenderer_texture(parent, "assets/spaghetti.png");
	
	// Draw the entire 400x400 texture.
	lucy_spriterenderer_source(
			parent,
			(lucy_rectangle) {
				0.0f,
				0.0f,
				400.0f,
				400.0f
			}
		);

	// Draw it at (0, 0) relative to our actor, and at original size.
	lucy_spriterenderer_dest(
			parent,
			(lucy_rectangle) {
				0.0f,
				0.0f,
				400.0f,
				400.0f
			}
		);

	// Now, let's set our actor's initial position. Actors always start at
	// (0, 0), but we're going to move ours down to (0, 160) so that it's centered
	// vertically.
	lucy_actor_set_position(parent, (lucy_vector2) { 0.0f, 160.0f });
}

/*
 * Now, we are going to write an update function. This will run on every frame, and
 * we can use all of the engine's commands to manipulate our actor however we like.
 */
void dog_update(lucy_component this)
{
	// We're going to make the image bounce between sides of the screen,
	// so let's keep track of which direction we're going.
	static float direction = 5.0f;

	// Now, let's check if we need to reverse direction.
	lucy_actor parent = lucy_parent_actor(this);
	lucy_vector2 pos = lucy_actor_get_position(parent);
	if (pos.x >= 1280 - 400)
		direction = -5.0f;
	else if (pos.x <= 0)
		direction = 5.0f;
	
	// Now, we'll transform our actor (relative to its current position)
	// by 5 or -5 on the x-axis. We have a useful shorthand by using Lucy's
	// scalar multiplication function on the unit X vector.
	lucy_actor_transform(parent, 1.0f, lucy_vector2_scalar(lucy_vector2_X, direction));
}

/*
 * Let's set up our game.
 */
int main()
{
	// First, we need to make an empty scene.
	lucy_scene doghouse = lucy_new_scene();

	// Now, we need an actor to represent a dog.
	lucy_actor dog = lucy_new_actor();

	// This time, we'll add our dog_update() function to our behavior.
	lucy_component_type dog_behavior = lucy_register_component(
			&dog_start, // dog_start() will run when the scene is loaded.
			&dog_update, // dog_update() will be run on every frame.
			NULL,
			0 // Needs no storage.
		);
	
	// Add the necessary components to the dog actor.
	lucy_add_component(dog, lucy_spriterenderer());
	lucy_add_component(dog, dog_behavior);

	// Make dog a member of the doghouse scene.
	lucy_attach_actor(doghouse, dog);
	
	// Now we can start the engine, kick back, and relax. The image should
	// move back and forth across the screen.
	lucy_load_scene(doghouse);
	lucy_run();

	// All done!
	return 0;
}
