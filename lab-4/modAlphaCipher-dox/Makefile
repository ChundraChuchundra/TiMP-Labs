CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = alpha-plus
SRCS     = main.cpp modAlphaCipher.cpp

all: $(TARGET)

$(TARGET): $(SRCS) modAlphaCipher.h
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)
	
clean:
	rm -f $(TARGET)

.PHONY: all run clean
