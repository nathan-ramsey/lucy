#ifndef LUCY_CORE
#define LUCY_CORE



#include <stdlib.h>



/*
 * All types in the Lucy engine are simply smart references to their internal
 * representation. This allows for high performance behind the scenes as well as easy
 * manipulation via Lucy's functions.
 */

// Smart reference to a scene.
typedef unsigned int lucy_scene;
// Indicates no scene.
#define lucy_NULL_SCENE 0

// Smart reference to an actor.
typedef unsigned int lucy_actor;
// Indicates no actor.
#define lucy_NULL_ACTOR 0

// Component type: refers to a template used to construct new instances of components.
typedef unsigned int lucy_component_type;
// Indicates no component type.
#define lucy_NULL_COMPONENT_TYPE 0

// Smart reference to a component instance.
typedef unsigned int lucy_component;
// Indicates no component.
#define lucy_NULL_COMPONENT 0



/*
 * Scenes: the game engine runs via these.
 * Each scene maintains a list of actors that will all interact with each other.
 */

// Creates a new scene.
lucy_scene lucy_new_scene();

// Destroys a scene.
void lucy_destroy_scene(lucy_scene scene);

// Makes a copy of a scene.
lucy_scene lucy_copy_scene(lucy_scene original);

// Adds an actor to a scene.
void lucy_add_actor(lucy_scene scene, lucy_actor actor);

// Removes an actor from a scene.
void lucy_remove_actor(lucy_actor actor);



/*
 * Actors: representation of a game object that can interact with other actors.
 * Actors' behaviors are controlled by a set of components that they maintain, which can be either
 * packaged with the engine or user-defined.
 */

// Creates a new actor.
lucy_actor lucy_new_actor();

// Makes a copy of an actor.
lucy_actor lucy_copy_actor(lucy_actor original);

// Adds a new instance of a component to an actor.
void lucy_add_component(lucy_actor actor, lucy_component_type type);

// Removes a component's instance from an actor.
void lucy_remove_component(lucy_actor actor, lucy_component_type type);

// Returns the instance of a component that is attached to the given actor.
lucy_component lucy_get_component(lucy_actor actor, lucy_component_type type);

// Returns the parent scene of an actor.
lucy_scene lucy_parent_scene(lucy_actor actor);



/*
 * Components: modular pieces of code that control actors' behavior and are updated/run
 * by the engine automatically.
 * Initially, a component must be 'registered' to get a component type. The component type is a
 * reference to a template used to construct new component instances. Each instance of a component
 * maintains its own metadata (independently of others of its type) as well as a block of storage
 * with user-defined size to store information. Additionally, each component is provided with three
 * user-defined functions: its start function runs when the instance is created, the update function
 * runs on each tick, and the destroy function runs when the instance is deleted.
 */

// Registers a new component.
lucy_component_type lucy_register_component(
		void (*start)(lucy_component),
		void (*update)(lucy_component),
		void (*destroy)(lucy_component),
		size_t storage_size
	);

// Returns a pointer to a component's storage block.
void *lucy_storage(lucy_component component);

// Returns the parent actor of a component.
lucy_actor lucy_parent_actor(lucy_component component);



/*
 * The engine will load a scene and then run it. When started, the engine will run until
 * it is stopped by calling the appropriate function. The loaded scene can also be changed at
 * any point.
 */

// Loads a scene into the engine.
void lucy_load_scene(lucy_scene scene);

// Returns the current scene.
lucy_scene lucy_current_scene();

// Starts the engine.
void lucy_start();

// Stops the engine.
void lucy_stop();

// Returns the game logic's update frequency (in Hz).
unsigned int lucy_fixed_update_freq();

// Sets the game logic's update frequency (not recommended).
void lucy_set_fixed_update_freq(unsigned int hz);



#endif
