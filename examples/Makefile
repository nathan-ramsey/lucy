# Where to find all the Lucy stuff.
INCLUDE_PATH = ../include
LIB_PATH = ../lib
SO_NAME = lucy.so

# Where to find all the SDL stuff.
SDL_PATH = /usr/local/include
SDL_PKGCONFIG = `pkg-config --cflags --libs sdl3 sdl3-image`

# Compiler flags.
SANITIZE = -fsanitize=address,leak,undefined
GCC_FLAGS = -O0 -g $(SANITIZE) -I$(INCLUDE_PATH) -L$(LIB_PATH) -l:$(SO_NAME) $(SDL_PKGCONFIG) -lm

# Tells the system where to find lucy.so.
LD_LIBRARY_EXP = export LD_LIBRARY_PATH=$(LIB_PATH):$$LD_LIBRARY_PATH



# Runs the program.
run:
	$(LD_LIBRARY_EXP) && ./example

# Runs with MangoHUD for real-time data.
fpstest:
	$(LD_LIBRARY_EXP) && mangohud --dlsym ./example

# Runs with linux-perf for under-the-hood stats
perf:
	$(LD_LIBRARY_EXP) && perf stat -d -d ./example

# Opens the executable in GDB.
gdb:
	$(LD_LIBRARY_EXP) && gdb ./example



# Compilation rules for each example.
spaghetti: spaghetti.c
	gcc $< $(GCC_FLAGS) -o example
spaghetti_animated: spaghetti_animated.c
	gcc $< $(GCC_FLAGS) -o example
swarm: swarm.c
	gcc $< $(GCC_FLAGS) -o example



# Remove the example binary.
clean:
	rm -rf example
