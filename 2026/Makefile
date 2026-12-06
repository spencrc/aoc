CXX=clang++
CXXFLAGS=--std=c++23 -Iinclude

.PHONY: clean

utility.o: common/utility.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.out: %/main.cpp utility.o
	$(CXX) $(CXXFLAGS) $< utility.o -o $@

clean:
	rm -f *.out *.o