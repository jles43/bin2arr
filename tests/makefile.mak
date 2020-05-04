CC=wcl386
CFLAGS=-xs -i=.. -D__TEST__

test: clopts_test.exe langgen_test.exe .SYMBOLIC
	clopts_test.exe
	langgen_test.exe

bin: clopts_test.exe langgen_test.exe .SYMBOLIC
	%null

clopts_test.exe : clopts_test.cpp ../clopts.cpp ../bin2arr.hpp bin2arr_test.cpp bin2arr_test.hpp testlib.cpp testlib.hpp &
../strbuild.cpp ../strbuild.hpp
	$(CC) $(CFLAGS) clopts_test.cpp testlib.cpp ..\clopts.cpp bin2arr_test.cpp ..\strbuild.cpp

langgen_test.exe : langgen_test.cpp ../langgen.cpp ../clopts.cpp ../bin2arr.hpp bin2arr_test.cpp bin2arr_test.hpp &
testlib.cpp testlib.hpp ../strbuild.cpp ../strbuild.hpp ../compat.cpp
	$(CC) $(CFLAGS) langgen_test.cpp testlib.cpp ..\langgen.cpp ..\clopts.cpp bin2arr_test.cpp ..\strbuild.cpp ..\compat.cpp

