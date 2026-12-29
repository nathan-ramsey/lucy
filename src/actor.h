#ifndef LUCY_SRC_ACTOR
#define LUCY_SRC_ACTOR





#include <stdbool.h>
#include <lucy/core.h>
#include "component.h"
#include "mempool.h"





// Max number of components that an actor can have.
#define MAX_CMPS 32





// Actor internal representation.
typedef struct __actor
{
	// List of all of this actor's components.
	lucy_component components[MAX_CMPS];
	// The scene that the actor is a part of.
	lucy_scene parent;
	// The actor's position.
	lucy_vector2 position;
	// True if the actor has been started, false otherwise.
	bool started;
} actor;





// Pool of all actors.
extern mempool actor_pool;





// Dereferences a lucy_actor into a plain actor *.
static inline actor *derefa(lucy_actor a)
{
	if (!a.null && mp_check(&actor_pool, a.index, a.generation))
		return (actor *) mp_get(&actor_pool, a.index);
	else
		return NULL;
	// TODO: throw an error when check fails
}





// Initializes all of an actor's components.
void start_actor(lucy_actor actor);

// Updates all of an actor's components.
void update_actor(lucy_actor actor);

// Destroys an actor.
void destroy_actor(lucy_actor actor);

// Destroys all actors and frees the mempool.
void destroy_all_actors();





#endif
