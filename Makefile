# Shared library output file.
TARGET = lucy.so

# Paths to include/, obj/, src/, and lib/ directories.
INCLUDE_PATH = include
LIB_PATH = lib
OBJ_PATH = obj
SRC_PATH = src

# SDL options.
SDL_PATH = /usr/local/include
SDL_INCL = -I$(SDL_PATH)
SDL_PKGCONFIG = `pkg-config --cflags --libs sdl3 sdl3-image`

# Shared library output file.
TARGET = $(LIB_PATH)/lucy.so

# GCC options.
COMPILE_OPT = -c -g -fPIC -O0 -Wall -Wextra -pedantic -std=c99 -MMD -MP
LINK_OPT = -shared
GCC_INCL = -I$(INCLUDE_PATH)
GCC_LINK = -L$(LIB_PATH)
SANITIZE = -fsanitize=address,leak,undefined



# Source files.
SRC_C = $(wildcard src/*.c) $(wildcard src/component/*.c)

# Generated .o files from the compiler.
OBJ_C = $(patsubst src/%.c, $(OBJ_PATH)/%.o, $(SRC_C))

# Dependency list.
DEPS = $(OBJ_C:.o=.d)



# Debug/release targets.
debug: $(TARGET)
release: $(TARGET)
release: COMPILE_OPT = -c -fPIC -O2 -std=c99 -MMD -MP



# Linking step.
$(TARGET): $(OBJ_C)
	@mkdir -p $(LIB_PATH)
	gcc $^ -o $@ $(SANITIZE) $(LINK_OPT) $(SDL_PKGCONFIG)

# Compilation step.
$(OBJ_PATH)/%.o: $(SRC_PATH)/%.c
	@mkdir -p $(OBJ_PATH) $(OBJ_PATH)/component
	gcc $(COMPILE_OPT) $(SANITIZE) $(GCC_INCL) $(SDL_INCL) $< -o $@ 



# Clean.
clean: 
	rm -rf $(LIB_PATH) $(OBJ_PATH)


