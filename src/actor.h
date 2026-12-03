#ifndef LUCY_SRC_ACTOR
#define LUCY_SRC_ACTOR



#include <stdbool.h>

#include <lucy/core.h>

#include "component.h"



// Max number of components that an actor can have.
#define MAX_CMPS 32

// Actor internal representation.
typedef struct actor
{
	// List of all of this actor's components.
	lucy_component components[MAX_CMPS];
	
	// The scene that the actor is a part of.
	lucy_scene parent;

	// Next actor slot that should be overwritten.
	lucy_actor next_free;
	// Whether or not this actor has been deleted.
	bool deleted;
} actor;

// Pool of all actors.
extern actor *actor_pool;

// Usage & allocation trackers for actor pool.
extern unsigned int actor_used, actor_alloc;

// Tracks the first element in the pool that should be overwritten.
extern lucy_actor actor_first_free;

// The lowest actor address ('zero')
#define FIRST_ACT 1



// Dereferences a lucy_actor into a plain actor *.
inline actor *derefa(lucy_actor a)
{
	return &actor_pool[a - FIRST_ACT];
}



// Initializes all of an actor's components.
void start_actor(lucy_actor actor);

// Updates all of an actor's components.
void update_actor(lucy_actor actor);

// Destroys an actor.
void destroy_actor(lucy_actor actor);



#endif
