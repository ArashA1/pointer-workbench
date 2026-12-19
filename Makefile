CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Werror -pedantic -O2
SANITIZE ?= -fsanitize=address,undefined
INCLUDES = -Iinclude

.PHONY: all test demo clean

all: build/test_linked_list build/job_queue

build/test_linked_list: tests/test_linked_list.cpp include/linked_list.hpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(SANITIZE) $(INCLUDES) tests/test_linked_list.cpp -o $@

build/job_queue: src/job_queue.cpp include/linked_list.hpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(SANITIZE) $(INCLUDES) src/job_queue.cpp -o $@

test: build/test_linked_list
	./build/test_linked_list

demo: build/job_queue
	./build/job_queue

clean:
	rm -rf build
