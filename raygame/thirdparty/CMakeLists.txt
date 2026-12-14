add_subdirectory(raylib)

# Enables JPG as a supported format for loading textures
target_compile_definitions(raylib PRIVATE SUPPORT_FILEFORMAT_JPG=1)