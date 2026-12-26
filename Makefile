CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra
SRCS := main.cpp gui.cpp gioco.cpp listaparole.cpp classifica.cpp utility.cpp

ifeq ($(OS),Windows_NT)
    TARGET := typing_game.exe
    LDFLAGS := -lraylib -lopengl32 -lgdi32 -lwinmm
else
    UNAME_S := $(shell uname -s)
    TARGET := typing_game
    ifeq ($(UNAME_S),Darwin)
        LDFLAGS := -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
    else
        LDFLAGS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
    endif
endif

all: $(TARGET)

$(TARGET): $(SRCS) utility.hpp listaparole.hpp classifica.hpp gioco.hpp gui.hpp
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
