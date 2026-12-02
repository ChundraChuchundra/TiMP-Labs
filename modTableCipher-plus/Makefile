CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = table-plus
SRCS     = main.cpp modTableCipher.cpp

all: $(TARGET)

$(TARGET): $(SRCS) modTableCipher.h
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)
	
clean:
	rm -f $(TARGET)

.PHONY: all run clean
