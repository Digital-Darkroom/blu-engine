PRESET ?= default

.PHONY: all configure build clean test package docs

all: configure clean build

configure:
	cmake --preset $(PRESET)

build:
	cmake --build --preset $(PRESET)

clean:
	cmake --build --preset $(PRESET) --target clean

test:
	echo "NOT YET ADDED"

package:
	cmake --install build/$(PRESET) --prefix build/stage/bluEngine-$(PRESET)

	mkdir -p build/dist

	tar -C build/stage -czf build/dist/bluEngine-$(PRESET).tar.gz bluEngine-$(PRESET)	

docs:
	doxygen Doxyfile