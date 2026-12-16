CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
GTK_CFLAGS = $(shell pkg-config --cflags gtk+-3.0)
GTK_LIBS = $(shell pkg-config --libs gtk+-3.0)

TARGET = proyectoAlg2
SOURCES = main.cpp \
          union_find/union_find.cpp \
          programacion_dinamica/programacion_dinamica.cpp \
          dijkstra/dijkstra.cpp \
          ui/ui.cpp \
          ui/union_find/union_find_view.cpp \
          ui/programacion_dinamica/programacion_dinamica_view.cpp \
          ui/dijkstra/dijkstra_view.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(GTK_CFLAGS) $(SOURCES) $(GTK_LIBS) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
