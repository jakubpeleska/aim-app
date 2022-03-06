CXX=g++
PKGCONFIG=allegro-5 allegro_font-5 allegro_dialog-5 allegro_image-5 allegro_primitives-5
CFLAGS=-g -Wall -Wextra `pkg-config --cflags ${PKGCONFIG}`
LDFLAGS=-lfftw3 `pkg-config --libs ${PKGCONFIG}`
INCLUDE=image/image_manager.hpp GUI/button.hpp GUI/gui_manager.hpp
DEBUGMODE=1
OBJS=main.cpp image/image_manager.cpp GUI/button.cpp GUI/gui_manager.cpp
OUT=main

all: main_rule

clean:
	rm -rf *.o main

main_rule: $(OBJS)
	$(CXX) $(OBJS) -o $(OUT) $(INCLUDE) $(CFLAGS) $(LDFLAGS)
