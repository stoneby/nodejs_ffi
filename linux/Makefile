# Makefile for AGA10 library on Linux

# Compiler and flags
CXX = g++
CXXFLAGS = -fPIC -Wall -Wextra -std=c++11
LDFLAGS = -shared

# Source files
SRCS = aga10.cpp detail.cpp therm.cpp
OBJS = $(SRCS:.cpp=.o)

# Target library
TARGET_LIB = libaga10.so

# Main executable
MAIN_SRC = main.cpp
MAIN_OBJ = main.o
MAIN_EXE = test_aga10

.PHONY: all clean

all: $(TARGET_LIB) $(MAIN_EXE)

# Rule to build the shared library
$(TARGET_LIB): $(OBJS)
	$(CXX) $(LDFLAGS) -o $(TARGET_LIB) $(OBJS)

# Rule to build the main executable
$(MAIN_EXE): $(MAIN_OBJ) $(TARGET_LIB)
	$(CXX) -o $(MAIN_EXE) $(MAIN_OBJ) -L. -laga10

# Rule to build object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Rule to build main.o
$(MAIN_OBJ): $(MAIN_SRC)
	$(CXX) $(CXXFLAGS) -c $(MAIN_SRC) -o $(MAIN_OBJ)

clean:
	rm -f $(OBJS) $(MAIN_OBJ) $(TARGET_LIB) $(MAIN_EXE)
