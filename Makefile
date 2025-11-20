main: main.cpp
	g++ -o main main.cpp `llvm-config --cxxflags --ldflags --system-libs --libs core` -g -O3