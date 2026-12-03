#ifndef LUCY_SRC_COMPONENT
#define LUCY_SRC_COMPONENT



#include <stdbool.h>

#include <lucy/core.h>



// Component template internal representation.
typedef struct cmp_tmp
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

// The pool of all component templates.
extern cmp_tmp *cmp_tmp_pool;

// Usage & allocation trackers for the template pool.
extern unsigned int cmp_tmp_used, cmp_tmp_alloc;

// The first component type to be given out.
#define FIRST_TYPE 1



// Dereferences a lucy_component_type into a plain cmp_tmp *.
inline cmp_tmp *dereft(lucy_component_type t)
{
	// TODO: sanitize input
	return &cmp_tmp_pool[t - FIRST_TYPE];
}



// Component internal representation.
typedef struct component
{
	// The component's type.
	lucy_component_type type;
	// Parent actor.
	lucy_actor parent;

	// Pointer to the storage block.
	void *storage;

	// The next component slot that should be overwritten.
	lucy_component next_free;
	// Whether or not this component has been deleted.
	bool deleted;
} component;

// Pool of all components.
extern component *component_pool;

// Usage & allocation trackers for the component pool.
extern unsigned int component_used, component_alloc;

// Tracks the first element in the pool that should be overwritten.
extern lucy_component cmp_first_free;

// The lowest component address ('zero').
#define FIRST_CMP 1



// Dereferences a lucy_component into a plain component *.
inline component *derefc(lucy_component c)
{
	// TODO: sanitize input
	return &component_pool[c - FIRST_CMP];
}



// Gets a component's type.
inline lucy_component_type type_of_cmp(lucy_component cmp)
{
	if (cmp == lucy_NULL_COMPONENT) return lucy_NULL_COMPONENT_TYPE;
	return component_pool[cmp - FIRST_CMP].type;
}



// Initializes a component.
void start_cmp(lucy_component cmp);

// Updates a component.
void update_cmp(lucy_component cmp);

// Destroys a component instance.
void destroy_cmp(lucy_component cmp);



// Creates a new instance of a component.
lucy_component cmp_new_instance(lucy_component_type type);



#endif
