# Compiler
CXX = g++

# Flags
CXXFLAGS = -O3 -std=c++17 -Wall

# Executable name
TARGET = lop

# Source directory
SRC_DIR = src

# Source files
SRC = $(SRC_DIR)/main.cpp \
      $(SRC_DIR)/optimization.cpp \
      $(SRC_DIR)/instance.c \
      $(SRC_DIR)/utilities.c \
      $(SRC_DIR)/timer.c

# Object files
OBJ = $(SRC:.cpp=.o)
OBJ := $(OBJ:.c=.o)

# Default rule
all: $(TARGET)

# Link executable
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

# Compile cpp files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile c files
%.o: %.c
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build
clean:
	rm -f $(OBJ) $(TARGET)

# Rebuild
rebuild: clean all