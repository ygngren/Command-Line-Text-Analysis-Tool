

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = textstat
OBJS     = main.o textstat.o strtools.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp textstat.h strtools.h
	$(CXX) $(CXXFLAGS) -c main.cpp

textstat.o: textstat.cpp textstat.h strtools.h
	$(CXX) $(CXXFLAGS) -c textstat.cpp

strtools.o: strtools.cpp strtools.h
	$(CXX) $(CXXFLAGS) -c strtools.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
