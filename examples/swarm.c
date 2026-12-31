#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <lucy/core.h>
#include <lucy/graphics.h>





/*
 * This start function utilizes component storage to keep track of which direction our
 * actor is moving.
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

	// Draw it at (0, 0) relative to our actor, and at 1/4 size.
	lucy_spriterenderer_dest(
			parent,
			(lucy_rectangle) {
				0.0f,
				0.0f,
				100.0f,
				100.0f
			}
		);

	// We're going to store a vector2 in our component's persistent storage.
	lucy_vector2 *velocity = lucy_storage(this);
	// We'll set it to a random direction at first.
	*velocity = (lucy_vector2) { rand() % 5 + 1, rand() % 5 + 1 };
	// Let's normalize it and then scale to a constant, so that all dogs are moving
	// at the same speed.
	*velocity = lucy_vector2_scalar(lucy_vector2_normalize(*velocity), 5.0f);
}

/*
 * Let's write an update function that makes the image carom off the borders of the screen,
 * like the DVD logo.
 */
void dog_update(lucy_component this)
{
	// Let's retrieve our current velocity first.
	lucy_vector2 *velocity = lucy_storage(this);

	// Now, let's make the dog bounce off the window borders.
	lucy_vector2 pos = lucy_actor_get_position(lucy_parent_actor(this));
	if (pos.x < 0 || pos.x > 1280 - 100)
		velocity->x *= -1;
	if (pos.y < 0 || pos.y > 720 - 100)
		velocity->y *= -1;

	// Finally, we'll apply the velocity to our actor.
	lucy_actor_transform(lucy_parent_actor(this), 1.0f, *velocity);
}

/*
 * We're going to use this function and global variable combo to make sure we can
 * use dog_behavior anywhere; very similar to a singleton pattern in object-oriented
 * design, if you are familiar with that.
 */
lucy_component_type _dog_behavior = (lucy_component_type) { .null = 1 };
lucy_component_type dog_behavior()
{
	if (_dog_behavior.null)
	{
		// When we register a component with persistent storage, we need to tell the
		// engine how much we need. This is very simple to do with the sizeof operator.
		_dog_behavior = lucy_register_component(
				&dog_start, // dog_start() will run when the scene is loaded.
				&dog_update, // dog_update() will be run on every frame.
				NULL,
				sizeof(lucy_vector2) // We need one vector2's worth of storage.
			);
		// Now, the engine will automatically allocate the requested amount of storage
		// for us, and we can retrieve it at will inside our start, update, and destroy
		// functions.
	}
	return _dog_behavior;
}





/*
 * For our "producer" actor, we'll need a custom behavior that creates a dog at a fixed
 * interval.
 */
uint32_t producer_timer = 0;
void producer_update(lucy_component this)
{
	// If the timer reaches 30, we'll reset it and create a dog.
	// (I.e.: create two dogs per second).
	if (producer_timer >= 30)
	{
		// Create a dog and add it to the same scene as the producer.
		lucy_actor dog = lucy_new_actor();
		lucy_add_component(dog, lucy_spriterenderer());
		lucy_add_component(dog, dog_behavior());
		lucy_attach_actor(lucy_parent_scene(lucy_parent_actor(this)), dog);

		// Reset the timer.
		producer_timer = 0;
	}

	// Increment the timer.
	producer_timer++;
}





/*
 * Hmmm. We need a way to cut down on the number of dogs... how about a component
 * that removes a dog at a given interval?
 */
uint32_t consumer_timer = 0;
void consumer_update(lucy_component this)
{
	// If the timer reaches 45, we'll reset it and remove a dog.
	if (consumer_timer >= 45)
	{
		// To access other actors in the scene, we'll need a data structure
		// called a scene iterator.
		lucy_new_scene_iterator(lucy_parent_scene(lucy_parent_actor(this)));
		// We don't need to store a reference to it; there is only one at a time,
		// and its lifetime ends when we return from this function.

		// We'll advance through the actor list a random of times between 1-10.
		for (uint32_t adv = rand() % 10 + 1; adv > 0; adv--)
			lucy_scene_iterator_next();
		// Scene iterators prevent you from moving past the last element of the list.
		
		// Now, we simply destroy the actor that our iterator points to, but only if
		// it is a dog.
		lucy_actor a = lucy_scene_iterator_get();
		if (!lucy_get_component(a, dog_behavior()).null)
			lucy_destroy_actor(a);
		// This is extra important because actors are not allowed to remove themselves.
		// Doing so will crash the engine.

		// Reset the timer.
		consumer_timer = 0;
	}

	// Increment the timer.
	consumer_timer++;
}





/*
 * Let's set up our game.
 */
int main()
{
	// Seed the pseudorandom number generator.
	srand((unsigned int) time(NULL));

	// First, we need to make an empty scene.
	lucy_scene doghouse = lucy_new_scene();

	// Now, we need a dog-producer and a dog-consumer.
	lucy_actor producer = lucy_new_actor();
	lucy_actor consumer = lucy_new_actor();
	// You may recognize this terminology from OS data structures...

	// Add our dog-producer and dog-consumer behaviors.
	lucy_component_type producer_behavior = lucy_register_component(
			NULL,
			&producer_update,
			NULL,
			0
		);
	lucy_add_component(producer, producer_behavior);
	lucy_component_type consumer_behavior = lucy_register_component(
			NULL,
			&consumer_update,
			NULL,
			0
		);
	lucy_add_component(consumer, consumer_behavior);

	// Make them members of the doghouse scene.
	lucy_attach_actor(doghouse, producer);
	lucy_attach_actor(doghouse, consumer);
	
	// Now we can start the engine, and soon a bunch of randomly bouncing
	// dog sprites will appear on screen.
	lucy_load_scene(doghouse);
	lucy_run();

	// All done!
	return 0;
}
