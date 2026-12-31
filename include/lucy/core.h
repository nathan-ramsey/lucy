#ifndef LUCY_CORE
#define LUCY_CORE





#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>





/* 
 * Cartesian 2D vectors, and useful operations to go with them.
 */



// Zero vector.
#define lucy_vector2_ZERO ((lucy_vector2) { 0.0f, 0.0f })
// Unit-X vector.
#define lucy_vector2_X ((lucy_vector2) { 1.0f, 0.0f })
// Unit-Y vector.
#define lucy_vector2_Y ((lucy_vector2) { 0.0f, 1.0f })



// Cartesian 2D vector.
typedef struct _lucy_vector2
{
	float x;
	float y;
} lucy_vector2;



// Adds u and v.
static inline lucy_vector2 lucy_vector2_add(lucy_vector2 u, lucy_vector2 v)
{
	return (lucy_vector2) { u.x + v.x, u.y + v.y };
}

// Subtracts v from u.
static inline lucy_vector2 lucy_vector2_subtract(lucy_vector2 u, lucy_vector2 v)
{
	return (lucy_vector2) { u.x - v.x, u.y - v.y };
}

// Multiplies u by a scalar c.
static inline lucy_vector2 lucy_vector2_scalar(lucy_vector2 u, float c)
{
	return (lucy_vector2) { u.x * c, u.y * c };
}

// Computes the dot product of u and v.
static inline float lucy_vector2_dot(lucy_vector2 u, lucy_vector2 v)
{
	return u.x * v.x + u.y * v.y;
}

// Computes the magnitude of u.
static inline float lucy_vector2_magnitude(lucy_vector2 u)
{
	return sqrtf(u.x * u.x + u.y * u.y);
}

// Returns u divided by its magnitude.
static inline lucy_vector2 lucy_vector2_normalize(lucy_vector2 u)
{
	return lucy_vector2_scalar(u, 1.0f / lucy_vector2_magnitude(u));
}





/*
 * 2D rectangles: used for drawing textures!
 */



// Rectangle.
typedef struct _lucy_rectangle
{
	float x;
	float y;
	float width;
	float height;
} lucy_rectangle;



// Shifts a lucy_rectangle by a lucy_vector2.
static inline void lucy_rectangle_offset(lucy_rectangle *rect, lucy_vector2 u)
{
	rect->x += u.x;
	rect->y += u.y;
}

// Scales a lucy_rectangle by a lucy_vector2.
static inline void lucy_rectangle_scale(lucy_rectangle *rect, lucy_vector2 u)
{
	rect->width *= u.x;
	rect->height *= u.y;
}





/*
 * All complex types in the Lucy engine are simply smart references to their internal
 * representation. This allows for high performance behind the scenes as well as easy
 * manipulation via Lucy's functions.
 */



// Smart reference to a scene.
typedef struct _lucy_scene
{
	uint32_t null : 1;
	uint32_t generation : 11;
	uint32_t index : 20;
} lucy_scene;

// Smart reference to an actor.
typedef struct _lucy_actor
{
	uint32_t null : 1;
	uint32_t generation : 11;
	uint32_t index : 20;
} lucy_actor;

// Component type: refers to a template used to construct new instances of components.
typedef struct _lucy_component_type
{
	uint32_t null : 1;
	uint32_t generation : 11;
	uint32_t index : 20;
} lucy_component_type;

// Smart reference to a component instance.
typedef struct _lucy_component
{
	uint32_t null : 1;
	uint32_t generation : 11;
	uint32_t index : 20;
} lucy_component;





/*
 * Scenes: the game engine runs via these.
 * Each scene maintains a list of actors that will all interact with each other.
 */



// An interface to iterate through actors in a scene.
typedef struct _lucy_scene_iterator lucy_scene_iterator;



// Creates a new scene.
lucy_scene lucy_new_scene();

// Destroys a scene.
void lucy_destroy_scene(lucy_scene scene);

// Makes a copy of a scene.
lucy_scene lucy_copy_scene(lucy_scene original);

// Adds an actor to a scene, giving it ownership.
void lucy_attach_actor(lucy_scene scene, lucy_actor actor);

// Removes an actor from its parent scene, revoking ownership.
void lucy_detatch_actor(lucy_actor actor);

// Create a new scene iterator.
void lucy_new_scene_iterator(lucy_scene scene);

// Increment the position of the scene iterator.
void lucy_scene_iterator_next();

// Returns the actor under the iterator's current position.
lucy_actor lucy_scene_iterator_get();

// Returns true if at the end of the actor list.
bool lucy_scene_iterator_boundary();





/*
 * Actors: representation of a game object that can interact with other actors.
 * Actors' behaviors are controlled by a set of components that they maintain, which can be either
 * packaged with the engine or user-defined.
 */



// Creates a new actor.
lucy_actor lucy_new_actor();

// Makes a copy of an actor.
lucy_actor lucy_copy_actor(lucy_actor original);

// Destroys an actor.
void lucy_destroy_actor(lucy_actor actor);

// Adds a new instance of a component to an actor.
void lucy_add_component(lucy_actor actor, lucy_component_type type);

// Removes a component's instance from an actor.
void lucy_remove_component(lucy_actor actor, lucy_component_type type);

// Returns the instance of a component that is attached to the given actor.
lucy_component lucy_get_component(lucy_actor actor, lucy_component_type type);

// Returns the parent scene of an actor.
lucy_scene lucy_parent_scene(lucy_actor actor);

// Returns an actor's position.
lucy_vector2 lucy_actor_get_position(lucy_actor actor);

// Sets an actor's position.
void lucy_actor_set_position(lucy_actor actor, lucy_vector2 pos);

// Transforms an actor's position: new position = old position * m + b.
void lucy_actor_transform(lucy_actor actor, float m, lucy_vector2 b);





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
void lucy_run();

// Stops the engine.
void lucy_stop();

// Returns the game logic's update frequency (in Hz).
uint32_t lucy_fixed_update_freq();

// Sets the game logic's update frequency (not recommended).
void lucy_set_fixed_update_freq(uint32_t hz);





#endif
