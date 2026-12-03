#ifndef LUCY_SRC_SCENE
#define LUCY_SRC_SCENE



#include <stdbool.h>

#include <lucy/core.h>

#include "actor.h"
#include "component.h"



// Scene internal representation.
typedef struct scene
{
	// Array of all this scene's actors.
	lucy_actor *actors;
	// Usage/allocation trackers for the actor array.
	unsigned int actors_used;
	unsigned int actors_alloc;

	// Reference to the next free scene slot.
	lucy_scene next_free;
	// True if this scene has been deleted.
	bool deleted;

	// True if the scene has already started running.
	bool has_started;
} scene;

// Pool of all scenes.
extern scene *scene_pool;

// Usage & allocation trackers for the scene pool.
extern unsigned int scene_used, scene_alloc;

// Reference to the next free scene slot.
extern lucy_scene scene_first_free;

// The lowest scene address ('zero')
#define FIRST_SCENE 1



// Dereferences a lucy_scene into a plain scene *.
inline scene *derefs(lucy_scene s)
{
	return &scene_pool[s - FIRST_SCENE];
}



// Starts all of a scene's actors.
void start_scene(lucy_scene scene);

// Updates all of a scene's actors.
void update_scene(lucy_scene scene);



#endif
