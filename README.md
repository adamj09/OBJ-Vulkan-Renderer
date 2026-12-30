# About
This is a primitive 3D renderer created using C++ and the Vulkan API. It is capable of loading .obj files with textures (1 texture per .obj).
This was a high school project created in 2023 for learning purposes. Before delving into this, I had no experience in C++ or Vulkan. As such, much of the code is derived from external resources.

These resources influenced the development of this project the most, though others were also used:
- [Brendan Galea's Vulkan Tutorial](https://www.youtube.com/watch?v=Y9U9IE0gVHA&list=PL8327DO66nu9qYVKLDmdLW_84-yE4auCR): for learning how to structure a basic Vulkan renderer in C++.
- [Vulkan Tutorial](https://vulkan-tutorial.com/): for getting started learning Vulkan.
- Of course, Vulkan's [documentation](https://docs.vulkan.org/spec/latest/index.html) and [specification](https://registry.khronos.org/vulkan/specs/).

# Goals (as of November 2026)
This project is no longer seeing any major work, and hasn't since ~June 2023. However, I do want to do the following when I have time:
- Document the codebase.
- Get rid of the .env.cmake file in favour of environment variables and CMake's automatic dependency management. This should make running this on many different systems less of a pain.
- Implement proper exception handling. Currently, and lazily, the entire program is wrapped in a single try-catch block; not ideal.
- The main branch contains unfinished code, and so the "latest version" probably won't even run. The version on branch 1.0.0 *should* run, however I need to make sure this is true on all systems.

# Running the Project (for now)
If you'd like to run the project, clone the v1.0.0 branch, as that is the latest *intended to be* working version, and make sure you have all the dependencies listed in the .env.cmake file.
=======
