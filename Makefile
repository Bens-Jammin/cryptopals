CXX = g++
CXXFLAGS = -Wall -std=c++20 -lssl -lcrypto
SRCS = $(wildcard *.cpp)
TARGET = crypto

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe