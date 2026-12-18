.ONESHELL:

all: clean build

clean:
	rm -rf build

build:
	mkdir build
	cd build
	cmake ..
	make

test: build
	ctest

.PHONY: clean build test
