CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = table-test
SRCS     = main.cpp testTableCipher.cpp modTableCipher.cpp

all: $(TARGET)

$(TARGET): $(SRCS) modTableCipher.h
	$(CXX) $(CXXFLAGS) $(SRCS) -lUnitTest++ -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
