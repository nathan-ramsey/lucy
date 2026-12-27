#ifndef LUCY_SRC_GRAPHICS
#define LUCY_SRC_GRAPHICS





#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>





// The game window.
extern SDL_Window *window;

// The renderer.
extern SDL_Renderer *renderer;





// Initializes graphics and creates the window & renderer.
void init_graphics();

// One iteration of the graphics loop.
void update_graphics();





#endif
