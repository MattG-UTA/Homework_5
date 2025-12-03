CXX = $(shell fltk-config --cxx)
DEBUG = -g
CXXFLAGS = $(shell fltk-config --cxxflags)
LDFLAGS = $(shell fltk-config --ldflags)
LINK = $(CXX)

TARGET	= CheckerGUI
SRCS 	= HW5.cpp checkerboard.cpp checkerpiece.cpp player.cpp computer.cpp
OBJS 	= HW5.o checkerboard.o checkerpiece.o player.o computer.o
 
.SUFFIXES: .o .cpp .fl

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(DEBUG) -c $<
%.cpp %h: %.fl
	fluid -c $<
	
all: $(TARGET)

$(TARGET): $(OBJS)
	$(LINK) -o $(TARGET) $(OBJS) $(LDFLAGS)
	
HW5.o : HW5.cpp
checkerboard.o: checkerboard.cpp
checkerpiece.o: checkerpiece.cpp
player.o: player.cpp
computer.o: computer.cpp

clean:
	rm -f $(TARGET) $(OBJS)
