CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

TARGET = proyectoAlg2
SOURCES = main.cpp \
          union_find/union_find.cpp \
          programacion_dinamica/programacion_dinamica.cpp \
          dijkstra/dijkstra.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
