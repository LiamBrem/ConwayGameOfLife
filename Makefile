CXX := clang++
CXXFLAGS := -Wall -Wextra -std=c++17
TARGET := main 
SRC := main.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

