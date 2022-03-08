CXX=g++
PKGCONFIG=allegro-5 allegro_font-5 allegro_dialog-5 allegro_image-5 allegro_primitives-5
CFLAGS=-g -Wall -Wextra `pkg-config --cflags ${PKGCONFIG}`
LDFLAGS=-lfftw3 `pkg-config --libs ${PKGCONFIG}`
INCLUDE=src/modifiers/image_manager.hpp src/GUI/button.hpp src/GUI/gui_manager.hpp
DEBUGMODE=1
OBJS=src/main.cpp src/modifiers/image_manager.cpp src/GUI/button.cpp src/GUI/gui_manager.cpp
OUT=main

all: main_rule

clean:
	rm -rf *.o main

main_rule: $(OBJS)
	$(CXX) $(OBJS) -o $(OUT) $(INCLUDE) $(CFLAGS) $(LDFLAGS)
