INCLUDE_PATH = ../include
LIB_PATH = ../lib
SO_NAME = lucy.so

# Easy way to run or use GDB to debug the program while importing the Lucy library.
run:
	export LD_LIBRARY_PATH=$(LIB_PATH):$$LD_LIBRARY_PATH && ./example
debug:
	export LD_LIBRARY_PATH=$(LIB_PATH):$$LD_LIBRARY_PATH && gdb ./example

# Compilation rules for each example.
acs0:
	gcc acs0.c -g -I$(INCLUDE_PATH) -L$(LIB_PATH) -l:$(SO_NAME) -o example
acs1:
	gcc acs1.c -g -I$(INCLUDE_PATH) -L$(LIB_PATH) -l:$(SO_NAME) -o example

# Remove the example binary.
clean:
	rm -rf example


