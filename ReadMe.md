# RayGame

## Overview

Raygame is a simple raylib based game framework. Raygame targets basic needs for quickly iterating creating games.  


## Build Steps

Requires CMake 3.26+ and Ninja with the Ninja Multi-Config generator.

```sh
cmake --preset default -DRAYGAME_BUILD_EXAMPLES=ON
cmake --build --preset debug
```

Build the release configuration with `cmake --build --preset release`.
