CXX := g++
CFLAGS := -Wall -Wextra -Iinclude -Isrc
#LIBS := -Llib/mingw -lglfw3 -lz -lopengl32 -lgdi32 -luser32 -lshell32 -lassimp -lz -std=c++23
LIBS := -Llib/linux -lglfw3 -lGL -lGLEW -ldl -lassimp -lz
SOURCES := src/*.cpp src/*.c
TARGET := test

build:
	g++ $(SOURCES) -o $(TARGET) $(CFLAGS) $(LIBS)

run:
	./$(TARGET)

clean:
	rm ./$(TARGET)

compatiablity_run:
	export LIBGL_ALWAYS_SOFTWARE=1 GALLIUM_DRIVER=llvmpipe && \
	LD_LIBRARY_PATH=. ./$(TARGET)
	
ctest: build compatiablity_run clean

test: build run clean

lsp_flags:
	rm compile_flags.txt
	echo $(CFLAGS) $(LIBS) | tr ' ' '\n' >> compile_flags.txt

