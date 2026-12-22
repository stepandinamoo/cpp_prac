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

asan:
	$(CXX) $(CXXFLAGS) -fsanitize=address -g $(INCLUDES) $(SRCS) -o main_asan
	./main_asan

clean:
	rm -f $(OBJS) $(TARGET) main_asan

.PHONY: all clean asan