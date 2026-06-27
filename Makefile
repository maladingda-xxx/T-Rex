CXX      = clang++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude $(shell sdl2-config --cflags)
LDFLAGS  = $(shell sdl2-config --libs)
OBJDIR   = build
SRCDIR   = src
TARGET   = dino_game

OBJS = $(OBJDIR)/main.o $(OBJDIR)/Dino.o $(OBJDIR)/Cactus.o

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) -o $@ $^ $(LDFLAGS)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR) $(TARGET)
