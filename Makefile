CXX ?= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude

epp: $(wildcard src/*) $(wildcard include/epp/*)
	$(CXX) $(CXXFLAGS) src/*.cpp -o epp -rdynamic -ldl

clean:
	rm -f epp
