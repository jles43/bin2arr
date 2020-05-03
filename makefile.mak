CC=wcl386
CFLAGS=-xs

bin2arr.exe : bin2arr.cpp clopts.cpp langgen.cpp arrgen.cpp bin2arr.hpp strbuild.cpp strbuild.hpp compat.cpp
	$(CC) $(CFLAGS) bin2arr.cpp clopts.cpp langgen.cpp arrgen.cpp strbuild.cpp compat.cpp


