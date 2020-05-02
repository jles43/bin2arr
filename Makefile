bin2arr : bin2arr.o clopts.o arrgen.o langgen.o
	c++ -g bin2arr.o clopts.o arrgen.o langgen.o -o bin2arr

bin2arr.o : bin2arr.cpp bin2arr.hpp
	c++ -c -g bin2arr.cpp

clopts.o : clopts.cpp bin2arr.hpp
	c++ -c -g clopts.cpp

arrgen.o : arrgen.cpp bin2arr.hpp
	c++ -c -g arrgen.cpp

langgen.o : langgen.cpp bin2arr.hpp
	c++ -c -g langgen.cpp
