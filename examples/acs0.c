#include <stdio.h>
#include <lucy/core.h>



// Simulate Lucy's behavior (100% realism).
void bark(lucy_component this)
{
	printf("WOOF ");
	fflush(stdout);
}



int main()
{
	// Create a beagle-terrier component.
	lucy_component_type beagleterrier = lucy_register_component(NULL, &bark, NULL, 0);
	// Add it to a new actor.
	lucy_actor lucy = lucy_new_actor();
	lucy_add_component(lucy, beagleterrier);
	// Add Lucy to her house.
	lucy_scene house = lucy_new_scene();
	lucy_add_actor(house, lucy);
	// Run the engine.
	lucy_load_scene(house);
	// Lucy will repeatedly bark, just like in real life.
	lucy_start();

	return 0;
}
