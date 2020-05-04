CC=wcl386
CFLAGS=-xs

HEADERS=bin2arr.hpp strbuild.hpp
SOURCES=bin2arr.cpp clopts.cpp langgen.cpp arrgen.cpp strbuild.cpp compat.cpp

bin2arr.exe : $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES)


