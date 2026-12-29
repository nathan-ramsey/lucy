#include <lucy/core.h>
#include <lucy/graphics.h>

/*
 * In order to set the image source file for our sprite renderer component,
 * we need our own custom component to do so in its start() function.
 *
 * We can't do it in main() - components can ONLY be modified during the
 * game loop, or errors will occur.
 *
 * This is not a bug; this maintains a strict invariant for how scenes, actors,
 * and components are initialized when we set up our game.
 */
void dog_start(lucy_component this)
{
	// We can use this shortcut function to set our texture source. It will look at
	// our parent actor and tell its lucy_spriterenderer component to load this
	// image file for us!
	lucy_spriterenderer_texture(lucy_parent_actor(this), "assets/spaghetti.png");
	// Note that the engine will never load the same texture twice. We can simply use
	// strings as identifiers for textures we want to use, and the engine automatically
	// retrieves the correct one.
	
	// Now, we need to tell the lucy_spriterenderer what area of the image we want it to
	// draw. This is a 400x400 PNG image, and we want to draw the whole thing.
	lucy_spriterenderer_source(
			lucy_parent_actor(this),
			(lucy_rectangle) {
				0.0f,
				0.0f,
				400.0f,
				400.0f
			}
		);

	// Finally, we tell the lucy_spriterenderer where on the screen we wish to display
	// our sprite. We can draw it at any position and any size we wish. Let's simply
	// draw it at 1.5x its original size, at (100, 100).
	lucy_spriterenderer_dest(
			lucy_parent_actor(this),
			(lucy_rectangle) {
				100.0f,
				100.0f,
				400.0f * 1.5f,
				400.0f * 1.5f
			}
		);
	// Note that the rectangle we give to this function, lucy_spriterenderer_dest,
	// will be offset by the parent actor's position; i.e., it is local to the actor.
}

/*
 * In main(), we will set up our game. You don't have to do it in main(), though; you
 * can write any number of helper functions to construct scenes procedurally.
 *
 * No simulation will occur until lucy_start() is called. When lucy_start() exits,
 * i.e. a call to lucy_stop() is made, all objects will be automatically erased from
 * memory; you do not have to manually free any memory, unless you explicitly wrote a
 * call to malloc() somewhere.
 */
int main()
{
	// First, we need to make an empty scene.
	lucy_scene doghouse = lucy_new_scene();

	// Now, we need an actor to represent a dog.
	lucy_actor dog = lucy_new_actor();

	// We need to define our own behavior in order to run our dog_start() function.
	// We do this by asking the engine to create a "component type" for us, which is
	// a template that we use to describe a behavior.
	lucy_component_type dog_behavior = lucy_register_component(
			&dog_start, // dog_start() will run when the scene is loaded.
			NULL,
			NULL,
			0 // Needs no storage.
		);
	
	// Components are simply instances of component types. They are owned entirely
	// by their parent actors, i.e. they are instantiated by attaching them to an actor,
	// and will be destroyed when they are removed from their parent. Here, we add
	// our custom behavior to the dog actor.
	lucy_add_component(dog, lucy_spriterenderer());
	lucy_add_component(dog, dog_behavior);
	// We need to add the spriterenderer first, because components are initialized in the
	// order that they are added. We need lucy_spriterenderer to be awake and listening
	// when we tell it where to find our texture.

	// Now, we need to make dog a member of our scene.
	lucy_attach_actor(doghouse, dog);
	// This gives doghouse ownership of dog; when doghouse is destroyed, dog will be
	// destroyed too. However, we may revoke this ownership by calling lucy_detatch_actor(),
	// in case we want to reuse the same actor across scenes.
	
	// Only a few things left to do: we load the scene and tell the engine to begin!
	lucy_load_scene(doghouse);
	lucy_run();

	// When lucy_start() returns, we know that unless we explicitly allocated memory in the
	// game loop that wasn't freed, all memory has been cleaned up.
	return 0;
}
