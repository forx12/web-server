# 简单版 Makefile
CXX = g++
CXXFLAGS = -std=c++11 -Wall -I./include
TARGET = webserver
SRCS = src/main.cpp src/server.cpp src/http_parser.cpp src/response_builder.cpp src/file_handler.cpp
OBJS = $(SRCS:.cpp=.o)
all: $(TARGET)
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
clean:
	rm -f $(OBJS) $(TARGET)
run: $(TARGET)
	./$(TARGET)
rebuild: clean all
.PHONY: all clean run rebuild