#include <application/ExampleApplication.hpp>
#ifdef __ANDROID__
#include <SDL3/SDL_main.h>
#elifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

int main(int argc, char* argv[]) {
    ExampleApplication exampleApplication;

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(exampleApplication.run, 0, false);
#else
    exampleApplication.run();
#endif

    return 0;
}
