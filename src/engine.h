#ifndef LUCY_SRC_ENGINE
#define LUCY_SRC_ENGINE





#include <stdbool.h>
#include <stdint.h>
#include <lucy/core.h>
#include "scene.h"





// Default logic frequency is 60 Hz.
#define DEFAULT_FIXED_UPDATE_FREQ 60

// Default fixed update time is (60 Hz) * (1B ns / s).
#define BILLION 1000000000
#define DEFAULT_FIXED_UPDATE_TIME (BILLION / DEFAULT_FIXED_UPDATE_FREQ)





// Fixed update frequency - the rate at which the engine's logic updates.
extern uint32_t fixed_update_freq;

// Fixed update time - the elapsed time in nanoseconds between each fixed update.
extern uint64_t fixed_update_time;

// Current scene loaded in the engine.
extern lucy_scene current_scene;

// Whether or not the engine is running.
extern bool engine_running;





#endif
