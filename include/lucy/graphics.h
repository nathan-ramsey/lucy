#ifndef LUCY_GRAPHICS
#define LUCY_GRAPHICS





#include <stdlib.h>
#include <lucy/core.h>





/*
 * Like in the core engine, the graphics engine also uses handles to manage internal
 * representations. This allows for increased performance behind the scenes and easy manipulation
 * from programmers using Lucy.
 */



// Null values.
#define lucy_NULL_SPRITE -1
#define lucy_NULL_TEXTURE -1



// Smart reference to a sprite.
typedef struct _lucy_sprite
{
	uint32_t null : 1;
	uint32_t generation : 11;
	uint32_t index : 20;
} lucy_sprite;

// Smart references to a texture.
typedef struct _lucy_texture
{
	uint32_t null : 1;
	uint32_t generation : 11;
	uint32_t index : 20;
} lucy_texture;





/*
 * Sprites: a single graphics object that is drawn to the screen.
 */



// Create a new sprite from a texture.
lucy_sprite lucy_new_sprite(lucy_texture texture);

// Copies a sprite.
lucy_sprite lucy_copy_sprite(lucy_sprite original);

// Sets a sprite's parent actor (gives it a local origin).
void lucy_sprite_set_parent(lucy_sprite sprite, lucy_actor actor);

// Destroys a sprite.
void lucy_destroy_sprite(lucy_sprite sprite);





/*
 * Textures: a wrapper for SDL textures that allows for straightforward loading and
 * management by Lucy users.
 */



// Load a texture from an image file.
lucy_texture lucy_load_texture(const char *path);

// Unloads a texture.
void lucy_unload_texture(lucy_texture texture);





/*
 * lucy_spriterenderer: Standard, simple, and flexible graphics component that 
 * draws a sprite to the screen.
 */



// Returns the component ID of lucy_spriterenderer.
lucy_component_type lucy_spriterenderer();

// Loads a texture for the lucy_spriterenderer to use.
void lucy_spriterenderer_texture(lucy_actor actor, const char *filepath);

// Sets drawing source of the given actor's lucy_spriterenderer component.
void lucy_spriterenderer_source(lucy_actor actor, lucy_rectangle source);

// Sets drawing destination of the given actor's lucy_spriterender.
void lucy_spriterenderer_dest(lucy_actor actor, lucy_rectangle dest);





#endif
