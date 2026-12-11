#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "graphics.h"



SDL_Renderer *renderer;

SDL_Window *window;



void init_graphics()
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		// Do something gracefully
	}

	window = SDL_CreateWindow("lucy indev", 1280, 720, 0);
	if (window == NULL)
	{
		// Do something gracefully
	}

	renderer = SDL_CreateRenderer(window, NULL);
	if (renderer == NULL)
	{
		// Do something gracefully
	}
}
