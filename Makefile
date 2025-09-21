
# === Makefile for Raylib C++ (with pkg-config fallback) ===

CXX      := g++
CXXFLAGS := -Wall -Wextra -O2
SRC      := $(wildcard *.cpp)
TARGET   := game

# Try pkg-config first; if it fails, use a hardcoded fallback for Linux/X11
PKG_OK   := $(shell pkg-config --exists raylib && echo yes || echo no)
ifeq ($(PKG_OK),yes)
RAYLIB   := $(shell pkg-config --cflags --libs raylib)
else
RAYLIB   := -lraylib -lGL -lm -ldl -lpthread -lrt -lX11
endif

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(RAYLIB)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
