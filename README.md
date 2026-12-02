# About The Project
Not trying to be a full blown game engine. But instead my testing grounds that might turn into a usable engine later on.

# How To Build
## Dependencies
You would beed these before you even start to build the project...
1. vulkan
2. volk
3. shaderc
4. cmake (Version 4.3+)
5. ninja
6. clang (CXX Version 23+)

## Build Structure
It's not important if you just wanna build and play around.\
But it wouldn't hurt to know how the build structure of Soda works...

There are 2 projects right now in Soda.

1. SodaEngine
    - It's a standalone library which will give you all the things a framework type of engine gives you.
1. SodaCan
    - It's the Editor for SodaEngine. It's upto the user to use it or not.

Both of them have their own CMakeLists.txt files. They both are seperate projects.

## Cloning The Repo
```shell
git clone https://github.com/NotCottonBall/Soda.git
```
```shell
cd Soda
```
All the dependencies will be cloned and installed thought CMake's FetchContent

## Building
### SodaEngine
We need to build SodaEngine first for everything to work...
```shell
cd SodaEngine
```
```shell
cmake --preset Clang-Debug
```
NOTE: Check CMakePresets.json to know all the existing presets and what they do.
```shell
cmake --build --preset Clang-Debug --target install
```

### SodaCan
Now, we can build SodaCan.
```shell
cd ../SodaCan
```
```shell
cmake --preset Clang-Debug
```
NOTE: Again, check CMakePresets.json in SodaCan too. If you wanna know about all the presets and what they do.
```shell
cmake --build --preset Clang-Debug
```

***

That's it...
The SodaCan bin is in the `Binary` Folder.\
You can just run it right now.
