#include <stdio.h>
#include <lucy/core.h>



// Make Lucy interactive.
void talk_to_dog(lucy_component this)
{
	printf("> ");
	char input[128];
	fgets(input, sizeof(input), stdin);
	// Lucy ignores what people say to her and just makes noise.
	printf("ARF ARF ARF ARF ARF\n");
}



int main()
{
	// Create a beagle-terrier component.
	lucy_component_type beagleterrier = lucy_register_component(NULL, &talk_to_dog, NULL, 0);
	// Add it to a new actor.
	lucy_actor lucy = lucy_new_actor();
	lucy_add_component(lucy, beagleterrier);
	// Add Lucy to her house.
	lucy_scene house = lucy_new_scene();
	lucy_add_actor(house, lucy);
	// Run the engine.
	lucy_load_scene(house);
	// We can now simulate a stubborn dog.
	lucy_start();

	return 0;
}
