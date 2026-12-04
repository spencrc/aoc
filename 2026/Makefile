CXX=clang++
CXXFLAGS=--std=c++23 -Iinclude

.PHONY: clean

%.out: %/main.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f *.out