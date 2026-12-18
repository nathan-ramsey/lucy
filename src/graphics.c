#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <lucy/core.h>
#include <lucy/graphics.h>

#include "graphics.h"
#include "sprite.h"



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



void update_graphics()
{
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderClear(renderer);
	// TODO: draw sprites n stuff
	renderables_draw();
	SDL_RenderPresent(renderer);

	// TODO: make events handled by their own subsystem
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		if (event.type == SDL_EVENT_QUIT)
		{
			lucy_stop();
		}
	}
}
	

