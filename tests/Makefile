
test: clopts_test langgen_test
	./clopts_test
	./langgen_test
	
gtest: clopts_gtest langgen_gtest
	./clopts_gtest
	./langgen_gtest
	
bin: clopts_test langgen_test

gbin: clopts_gtest

GTEST_LIB = ../../gtest/lib/
GTEST_INCLUDE = ../../googletest/googletest/include

CLOPTS_EXTSOURCES = ../clopts.cpp ../strbuild.cpp
CLOPTS_EXTHEADERS = ../bin2arr.hpp ../strbuild.hpp
CLOPTS_INTSOURCES = bin2arr_test.cpp testlib.cpp
CLOPTS_INTHEADERS = bin2arr_test.hpp testlib.hpp

LANGGEN_EXTSOURCES = ../clopts.cpp ../langgen.cpp ../strbuild.cpp
LANGGEN_EXTHEADERS = ../bin2arr.hpp ../strbuild.hpp
LANGGEN_INTSOURCES = bin2arr_test.cpp testlib.cpp
LANGGEN_INTHEADERS = bin2arr_test.hpp testlib.hpp

GTEST_LIBRARIES = ${GTEST_LIB}libgtest.a ${GTEST_LIB}libgtest_main.a -lpthread

clopts_gtest: clopts_gtest.cpp $(CLOPTS_EXTSOURCES) $(CLOPTS_EXTHEADERS)
	c++ -D__TEST__ -g -I.. -I${GTEST_INCLUDE} clopts_gtest.cpp ${CLOPTS_EXTSOURCES} ${GTEST_LIBRARIES} -o clopts_gtest

clopts_test : clopts_test.cpp ${CLOPTS_INTSOURCES} ${CLOPTS_INTHEADERS} ${CLOPTS_EXTSOURCES} ${CLOPTS_EXTHEADERS}
	c++ -D__TEST__ -g -I.. clopts_test.cpp ${CLOPTS_INTSOURCES} ${CLOPTS_EXTSOURCES} -o clopts_test

langgen_gtest : langgen_gtest.cpp ${LANGGEN_EXTSOURCES} ${LANGGEN_EXTHEADERS}
	c++ -D__TEST__ -g -I.. -I${GTEST_INCLUDE} langgen_gtest.cpp ${LANGGEN_EXTSOURCES} ${GTEST_LIBRARIES} -o langgen_gtest

langgen_test : langgen_test.cpp ${LANGGEN_INTSOURCES} ${LANGGEN_INTHEADERS} ${LANGGEN_EXTSOURCES} ${LANGGEN_EXTHEADERS}
	c++ -D__TEST__ -g -I.. langgen_test.cpp ${LANGGEN_INTSOURCES} ${LANGGEN_EXTSOURCES} -o langgen_test
	
