CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
TEST_LIBS = -lUnitTest++

A = Gronsfeld
R = RouteCipher

.PHONY: all tests test clean
all: gronsfeld route

gronsfeld: $(A)/main.o $(A)/modAlphaCipher.o
	$(CXX) $(LDFLAGS) $^ -o $@

route: $(R)/main.o $(R)/RouteCipher.o
	$(CXX) $(LDFLAGS) $^ -o $@

tests: test_gronsfeld test_route

test_gronsfeld: $(A)/testModAlphaCipher.o $(A)/modAlphaCipher.o
	$(CXX) $(LDFLAGS) $^ -o $@ $(TEST_LIBS)

test_route: $(R)/testRouteCipher.o $(R)/RouteCipher.o
	$(CXX) $(LDFLAGS) $^ -o $@ $(TEST_LIBS)

test: tests
	./test_gronsfeld
	./test_route

%.o: %.cpp Makefile
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(wildcard $(A)/*.d $(R)/*.d)

clean:
	rm -f gronsfeld route test_gronsfeld test_route
	rm -f $(A)/*.o $(A)/*.d $(R)/*.o $(R)/*.d
