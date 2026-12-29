# lucy



<p align="center">
  <img width="512" height="512" alt="lucy" src="https://github.com/user-attachments/assets/6bcce0a3-7161-45ae-a31e-a350065079ac" />
  <br/>
  <em>The project's namesake.</em>
</p>

**lucy** is a 2D game/simulation engine written in C, targeted at the x86_64 GNU/Linux environment. It is named after a real dog named Lucy, so you could even call it my "pet project."

lucy is intended to be small, light, and fast, just like the dog. It exposes an invariant-based API that makes usage simple for developers, while also enabling high performance on the backend. Its graphics module exposes a simplified wrapper for hardware-accelerated SDL3 graphics. Architecturally, it uses an actor-component system similar to the design of the Unity game engine.

**Currently, lucy is in early development.** There are many key features missing, including actor-to-actor interactions, a variety of graphics functions, and a physics system. Additionally, the engine may turn out to be incredibly unstable and buggy, as it has been only minimally tested. However, the core of the engine is functional, and you are welcome to download it and try for yourself! There are two minimal examples in the `examples/` directory, featuring comments that demonstrate the engine's functionality.

In early test firings of the indev version (on my laptop: AMD Ryzen 7 7735HS, 16GB RAM, NVIDIA GeForce RTX 4060 Laptop), lucy achieved a stable 23fps while running 100,000 actors doing simulated work, on a single core. In another test on the same machine, it handled over 6,000 sprites before the framerate dropped below 60fps. While the project's in-development nature makes it difficult to get a real benchmark for its performance, the early results have been encouraging.



## Features

- API that aims at predictable behavior and internal memory safety if invariants are not broken.
- High single-core performance, stemming from its low-level nature.
- Simple yet powerful hardware-accelerated graphics library, built on SDL3.
- Intuitive architecture similar to Unity's, that allows developers to easily write their own behaviors and use them in the engine.



## Using lucy

**Notice: lucy is currently in early development, and the only supported platform is x86_64 GNU/Linux.**

### Prerequisites

- `gcc` (GNU C Compiler).
- `make`.
- `pkg-config`.
- `SDL3` and `SDL3_image` libraries. See the SDL docs for how to install them on your system.

### Compiling lucy

lucy includes a `Makefile` at the root of the project, so `cd` into it and run `make release`. This will generate a `lib/` folder containing a file called `lucy.so`. If the compiler cannot locate the SDL3 headers, open the `Makefile` and edit the `SDL_PATH` variable to wherever they are installed on your computer.

### Using lucy in Your Program

lucy's headers are located in the `include/` directory, so to use them you will need to add this directory to your `gcc` command with the `-I` flag. Then, you can `#include <lucy/core.h>`, or any of the other headers.

When compiling your program, you will also need to link it against the shared library, `lucy.so`, `SDL3` and `SDL3_image` (using `pkg-config` is best), as well as the C standard math library.

Sample command:

`gcc my_program.c -Ipath/to/lucy/include -Lpath/to/lucy/lib -l:lucy.so $(pkg-config --cflags --libs sdl3 sdl3-image) -lm -o my_program`

To run the resulting program:

`export LD_LIBRARY_PATH=path/to/lucy/lib:$LD_LIBRARY_PATH && ./my_program`



## License

lucy is distributed under the GNU Lesser General Public License v3.0. You can find the full text and terms of the license in `LICENSE`, or at https://www.gnu.org/licenses/lgpl-3.0.en.html.



## Generative AI Statement

lucy's code is written by hand, and all engineering decisions were made by a human. I used AI as a reference, to decode error messages, and for some code review, not to write the engine.
