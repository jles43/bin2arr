
test: clopts_test langgen_test
	./clopts_test
	./langgen_test
	
bin: clopts_test langgen_test

clopts_test : clopts_test.cpp ../clopts.cpp ../bin2arr.hpp bin2arr_test.cpp bin2arr_test.hpp testlib.cpp testlib.hpp ../strbuild.cpp ../strbuild.hpp
	c++ -D__TEST__ -g -I.. clopts_test.cpp testlib.cpp ../clopts.cpp bin2arr_test.cpp ../strbuild.cpp -o clopts_test

langgen_test : langgen_test.cpp ../langgen.cpp ../clopts.cpp ../bin2arr.hpp bin2arr_test.cpp bin2arr_test.hpp testlib.cpp testlib.hpp ../strbuild.cpp ../strbuild.hpp
	c++ -D__TEST__ -g -I.. langgen_test.cpp testlib.cpp ../langgen.cpp bin2arr_test.cpp ../clopts.cpp ../strbuild.cpp -o langgen_test
