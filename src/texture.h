#ifndef LUCY_SRC_TEXTURE
#define LUCY_SRC_TEXTURE





#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <lucy/graphics.h>
#include "mempool.h"





// Internal representation for the engine's textures.
typedef struct __texture
{
	// The filepath of the original image - used as an identifier.
	char file[256];
	// Pointer to the SDL texture.
	SDL_Texture *sdl_texture;
} texture;





// Pool of all textures.
extern mempool texture_pool;





// Dereferences a lucy_texture into a texture *.
static inline texture *derefx(lucy_texture x)
{
	if (!x.null && mp_check(&texture_pool, x.index, x.generation))
		return (texture *) mp_get(&texture_pool, x.index);
	else
		return NULL;
	// TODO: throw an error when check fails
}





// Loads an SDL texture.
SDL_Texture *load_sdl_texture(const char *path);

// Frees all texture memory.
void destroy_all_textures();





#endif
