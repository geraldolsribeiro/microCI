%_c: %.c
	$(CC) -Wall $< -o $@

%_cpp: %.cpp
	$(CXX) -Wall $< -o $@

all:
	../../../bin/microCI | bash

clean:
	$(RM) prog_c prog_cpp prog_c_gcc prog_cpp_gcc prog_c_clang prog_cpp_clang output.txt
