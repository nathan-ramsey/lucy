#ifndef LUCY_SRC_SCENE
#define LUCY_SRC_SCENE





#include <stdbool.h>
#include <lucy/core.h>
#include "actor.h"
#include "component.h"
#include "mempool.h"





// Scene internal representation.
typedef struct __scene
{
	// Array of all this scene's actors.
	mempool actors;
	// True if the scene has already started running.
	bool started;
} scene;





// Pool of all scenes.
extern mempool scene_pool;





// Dereferences a lucy_scene into a plain scene *.
static inline scene *derefs(lucy_scene s)
{
	return (scene *) mp_get(&scene_pool, s);
}





// Starts all of a scene's actors.
void start_scene(lucy_scene scene);

// Updates all of a scene's actors.
void update_scene(lucy_scene scene);

// Destroys all scenes.
void destroy_all_scenes();





#endif
