#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <lucy/graphics.h>
#include "graphics.h"
#include "mempool.h"
#include "texture.h"





mempool texture_pool = MEMPOOL_INIT(sizeof(texture));





lucy_texture lucy_load_texture(const char *path)
{
	lucy_texture res = mp_add(&texture_pool);
	derefx(res)->sdl_texture = load_sdl_texture(path);
	return res;
}





SDL_Texture *load_sdl_texture(const char *path)
{
	SDL_Surface *surface = IMG_Load(path);
	if (surface == NULL)
	{
		// Throw an error
	}

	SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (texture == NULL)
	{
		// Throw an error
	}

	return texture;
}
