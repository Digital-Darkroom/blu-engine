#include <MXSimApplication.hpp>

int main(int argc, char* argv[]) {
    MXSimApplication application({.tickRate = 128});

    return application.run();
}
