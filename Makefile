CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra
TARGET := main
SRCS := $(wildcard src/*.cpp)
OBJS := $(SRCS:.cpp=.o)
INCLUDES := -Iinclude

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean