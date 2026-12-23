CXX = g++
CXXFLAGS = -Wall -std=c++20 -I.
COMMON = math-utils.cpp

SET ?= 1
CH  ?= 01
# accept both CH=6 and CH=06
CH  := $(strip $(CH))
CH  := $(if $(filter 1 2 3 4 5 6 7 8 9,$(CH)),0$(CH),$(CH))

SRC = set$(SET)/challenge-$(CH).cpp
BIN = build/set$(SET)-challenge-$(CH)

.PHONY: challenge run test clean all

all: challenge

challenge: $(BIN)

$(BIN): $(SRC) $(COMMON)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -o $(BIN) $(SRC) $(COMMON)

run: $(BIN)
	./$(BIN)

test: $(COMMON) tests.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -o build/test_runner $(COMMON) tests.cpp
	./build/test_runner

clean:
	rm -rf build
