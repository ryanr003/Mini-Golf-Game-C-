CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic

TARGET = minigolf

SRCS = main.cpp MiniGolf.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

main.o: main.cpp MiniGolf.h
MiniGolf.o: MiniGolf.cpp MiniGolf.h

.PHONY: all clean run