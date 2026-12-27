#ifndef LUCY_SRC_COMPONENT
#define LUCY_SRC_COMPONENT





#include <stdbool.h>
#include <lucy/core.h>
#include "mempool.h"





// Component template internal representation.
typedef struct __cmp_tmp
{
	// Start/update/destroy functions.
	void (*start)(lucy_component);
	void (*update)(lucy_component);
	void (*destroy)(lucy_component);
	// Size of the component's storage block.
	size_t strg_size;
	// Copy of the component's type.
	lucy_component_type type;
} cmp_tmp;

// Component internal representation.
typedef struct __component
{
	// The component's type.
	lucy_component_type type;
	// Parent actor.
	lucy_actor parent;
	// Pointer to the storage block.
	void *storage;
} component;





// The pool of all component templates.
extern mempool cmp_tmp_pool;

// Pool of all components.
extern mempool component_pool;





// Dereferences a lucy_component_type into a cmp_tmp *.
static inline cmp_tmp *dereft(lucy_component_type t)
{
	return (cmp_tmp *) mp_get(&cmp_tmp_pool, t);
}

// Dereferences a lucy_component into a component *.
static inline component *derefc(lucy_component c)
{
	return (component *) mp_get(&component_pool, c);
}

// Gets a component's type.
static inline lucy_component_type type_of_cmp(lucy_component cmp)
{
	if (cmp == lucy_NULL_COMPONENT) return lucy_NULL_COMPONENT_TYPE;
	return derefc(cmp)->type;
}





// Frees all component-used memory.
void component_free_all();

// Initializes a component.
void start_cmp(lucy_component cmp);

// Updates a component.
void update_cmp(lucy_component cmp);

// Destroys a component instance.
void destroy_cmp(lucy_component cmp);

// Creates a new instance of a component.
lucy_component cmp_new_instance(lucy_component_type type);





#endif
