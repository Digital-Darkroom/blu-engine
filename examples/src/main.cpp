#include <application/ExampleApplication.hpp>
#ifdef __ANDROID__
#include <SDL3/SDL_main.h>
#endif

int main(int argc, char* argv[]) {
    ExampleApplication exampleApplication;

    exampleApplication.run();

    return 0;
}
