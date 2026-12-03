CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = alpha-test
SRCS     = main.cpp testAlphaCipher.cpp modAlphaCipher.cpp

all: $(TARGET)

$(TARGET): $(SRCS) modAlphaCipher.h
	$(CXX) $(CXXFLAGS) $(SRCS) -lUnitTest++ -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
