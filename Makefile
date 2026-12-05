PRESET ?= default

.PHONY: all configure build clean test package docs

all: configure build

configure:
	cmake --preset $(PRESET) -S .

build:
	cmake --build --preset $(PRESET)

clean:
	cmake --build --preset $(PRESET) --target clean

test:
	echo "NOT YET ADDED"

package:
	echo "NOT YET ADDED"

docs:
	doxygen Doxyfile