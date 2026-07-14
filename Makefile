CXX		 = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LIBS     = -lgtest -lgtest_main -pthread
TARGET   = test_list_doubly_linked

$(TARGET): test_list_doubly_linked.cc list_doubly_linked.h
	$(CXX) $(CXXFLAGS) test_list_doubly_linked.cc -o $(TARGET) $(LIBS)

run: $(TARGET)
	./$(TARGET)