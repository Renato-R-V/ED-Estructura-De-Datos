CXXFLAGS ?= -std=c++14 -Wall -Wextra -pedantic

usoarbolbinario: usoarbolbinario.cpp serializacion.h bintree.h bintree.hxx node.hxx
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) usoarbolbinario.cpp $(LDFLAGS) $(LDLIBS) -o $@

.PHONY: clean
clean:
	$(RM) usoarbolbinario
