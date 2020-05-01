
test: clopts_test langgen_test
	./clopts_test
	./langgen_test
	
bin: clopts_test langgen_test

clopts_test : clopts_test.cpp ../clopts.cpp ../bin2arr.hpp bin2arr_test.cpp bin2arr_test.hpp testlib.cpp testlib.hpp
	c++ -D__TEST__ -g clopts_test.cpp testlib.cpp ../clopts.cpp bin2arr_test.cpp -o clopts_test

langgen_test : langgen_test.cpp ../langgen.cpp ../clopts.cpp ../bin2arr.hpp bin2arr_test.cpp bin2arr_test.hpp testlib.cpp testlib.hpp
	c++ -D__TEST__ -g langgen_test.cpp testlib.cpp ../langgen.cpp bin2arr_test.cpp ../clopts.cpp -o langgen_test
