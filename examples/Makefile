# Where to find all the Lucy stuff.
INCLUDE_PATH = ../include
LIB_PATH = ../lib
SO_NAME = lucy.so

# Where to find all the SDL stuff.
SDL_PATH = /usr/local/include
SDL_PKGCONFIG = `pkg-config --cflags --libs sdl3 sdl3-image`

# Compiler flags.
GCC_FLAGS = -O0 -g -fsanitize=address,leak,undefined -I$(INCLUDE_PATH) -L$(LIB_PATH) -l:$(SO_NAME) $(SDL_PKGCONFIG)

LD_LIBRARY_EXP = export LD_LIBRARY_PATH=$(LIB_PATH):$$LD_LIBRARY_PATH

# Easy way to run or use GDB to debug the program while importing the Lucy library.
run:
	$(LD_LIBRARY_EXP) && ./example
fpstest:
	$(LD_LIBRARY_EXP) && mangohud --dlsym ./example
perf:
	$(LD_LIBRARY_EXP) && perf stat -d -d ./example
debug:
	$(LD_LIBRARY_EXP) && gdb ./example

# Compilation rules for each example.
acs0:
	gcc acs0.c $(GCC_FLAGS) -o example
acs1:
	gcc acs1.c $(GCC_FLAGS) -o example
sprite0:
	gcc sprite0.c $(GCC_FLAGS) -o example
sprite1:
	gcc sprite1.c $(GCC_FLAGS) -o example
stresstest0:
	gcc stresstest0.c $(GCC_FLAGS) -o example

# Remove the example binary.
clean:
	rm -rf example


