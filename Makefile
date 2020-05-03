#DEBUG=1

ifdef DEBUG
CFLAGS=-g
endif

CPP = c++ ${CFLAGS}

bin2arr : bin2arr.o clopts.o arrgen.o langgen.o
	${CPP} bin2arr.o clopts.o arrgen.o langgen.o -o bin2arr

bin2arr.o : bin2arr.cpp bin2arr.hpp
	${CPP} -c bin2arr.cpp

clopts.o : clopts.cpp bin2arr.hpp
	${CPP} -c clopts.cpp

arrgen.o : arrgen.cpp bin2arr.hpp
	${CPP} -c arrgen.cpp

langgen.o : langgen.cpp bin2arr.hpp
	${CPP} -c langgen.cpp
