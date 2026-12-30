# About
This was a high school project created in 2023 for learning purposes. Before delving into this, I had no experience in C++, Vulkan, or computer graphics for that matter. As such, much of the code is derived from external resources and has been modified to my liking. While I would approach things differently if I were to recreate this program today, I'm still happy with the outcome.

These resources influenced the development of this project the most, though others were also used:
- [Brendan Galea's Vulkan Tutorial](https://www.youtube.com/watch?v=Y9U9IE0gVHA&list=PL8327DO66nu9qYVKLDmdLW_84-yE4auCR): for learning how to structure an object-oriented renderer, which helped improve my understanding of renderers and their design philosophy tremendously.
- [Vulkan Tutorial](https://vulkan-tutorial.com/): for getting started learning the basics of Vulkan - at a high level.
- Of course, Vulkan's [documentation](https://docs.vulkan.org/spec/latest/index.html) and [specification](https://registry.khronos.org/vulkan/specs/), for a deeper understanding of the Vulkan API, extremely useful for debugging. 

# Goals (as of December 2026)
This project is no longer seeing any major work, and hasn't since ~June 2023. However, I do want to do the following when I have time:
- Document the codebase.
- Implement proper exception handling. Currently, the entire program is wrapped in a single try-catch block, so recoverable errors are not currently dealt with. While there are few recoverable errors (this is mostly Vulkan boilerplate), stuff like failing to load a an obj file could be better handled. 

# Running the Project
To run, make sure you have vcpkg, the Vulkan SDK, CMake, and a C++ compiler installed (with both their environment variables set). Use CMake to build the program. Use the CMake release presets for optimal performance; debug presets to enable validation layers and other useful stuff if you'd like to modify the program.
