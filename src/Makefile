C = g++
CFLAGS = -Wall -Werror -Wextra -std=c++20 -lstdc++
SANIFLAGS = -g -O0 -fsanitize=leak -fsanitize=address -fsanitize=undefined -fsanitize=unreachable
VALFLAGS = --tool=memcheck --leak-check=yes --track-origins=yes -s
TESTLIBS = $(shell pkg-config --libs gtest gmock)
# TESTLIBS = -lgtest -lgmock -pthread
SRCFILES = $(wildcard core/s21_*.cpp) $(wildcard addon/s21_*.cpp)
OBJFILES = $(notdir $(SRCFILES:.cpp=.o))
SANIFILES = $(notdir $(SRCFILES:.cpp=_sani.o))
VALFILES = $(notdir $(SRCFILES:.cpp=_val.o))
TESTFILES = $(wildcard tests/*.cpp)
TESTOBJFILES = $(notdir $(TESTFILES:.cpp=.o))
GCOVOBJ = $(addprefix gcov_report/, $(notdir $(SRCFILES:.cpp=_gcov.o)))
MINITEST = minitest.cpp

all: s21_matrix_oop.a

################
# BUILD
################

s21_matrix_oop.a: $(OBJFILES)
	ar rc $@ $(OBJFILES)
	ranlib $@

%.o: core/%.cpp
	$(C) -c $(CFLAGS) $<

%.o: addon/%.cpp
	$(C) -c $(CFLAGS) $<

################
# DEBUG
################

# target for vscode task - do not use manually
debug:
	$(C) -g $(CFLAGS) $(SRCFILES) $(MINITEST) -o debug

################
# SANITIZER
################

sani: $(SANIFILES) $(TESTOBJFILES)
# 	$(C) $(CFLAGS) $(SANIFLAGS) $(SANIFILES) $(MINITEST) -o $@ && ./$@
	$(C) $(CFLAGS) $(SANIFLAGS) $(SANIFILES) $(TESTOBJFILES) $(TESTLIBS) -o $@ && ./$@ --gtest_brief=1

msani: $(SANIFILES)
	$(C) $(CFLAGS) $(SANIFLAGS) $(SANIFILES) $(MINITEST) -o $@ && ./$@

%_sani.o: core/%.cpp
	$(C) -c $(CFLAGS) $(SANIFLAGS) -o $@ $<

%_sani.o: addon/%.cpp
	$(C) -c $(CFLAGS) $(SANIFLAGS) -o $@ $<

################
# VALGRIND
################

val: $(VALFILES) $(TESTOBJFILES)
	$(C) -g $(CFLAGS) $(VALFILES) $(TESTOBJFILES) $(TESTLIBS) -o $@
	valgrind $(VALFLAGS) ./$@ --gtest_brief=1

mval: $(VALFILES)
	$(C) -g $(CFLAGS) $(VALFILES) $(MINITEST) -o $@
	valgrind $(VALFLAGS) ./$@

%_val.o: core/%.cpp
	$(C) -c -g $(CFLAGS) -o $@ $<

%_val.o: addon/%.cpp
	$(C) -c -g $(CFLAGS) -o $@ $<

################
# MINITEST
################

minitest: $(OBJFILES)
	$(C) $(CFLAGS) $(OBJFILES) $(MINITEST) -o $@ && ./$@

################
# TESTS
################

test: $(TESTOBJFILES) s21_matrix_oop.a
	$(C) $< s21_matrix_oop.a $(TESTLIBS) -o tests/$@
	./tests/$@ --gtest_brief=1

%.o: tests/%.cpp
	$(C) -c $(CFLAGS) $<

################
# GCOV_REPORT
################

gcov_report: gcov_report_helper
	cd gcov_report
	./gcov_report/test
	gcov -l -p -c *.gcno
	-rm -rf test-asd*
	gcovr -e "tests/*" --html --html-details -o gcov_report/gcov_report.html	
	open gcov_report/gcov_report.html 

gcov_report_helper: gcov_report_dir $(GCOVOBJ) $(TESTOBJFILES)
	$(C) $(CFLAGS) --coverage $(GCOVOBJ) $(TESTOBJFILES) -o gcov_report/test $(TESTLIBS)

gcov_report_dir:
	mkdir -p gcov_report

gcov_report/%_gcov.o: core/%.cpp
	$(C) -c $(CFLAGS) --coverage -o $@ $<

gcov_report/%_gcov.o: addon/%.cpp
	$(C) -c $(CFLAGS) --coverage -o $@ $<

################
# DOXYGEN
################

doc:
	rm -rf ../docs/*
	cd ../ && doxygen Doxyfile
	open ../docs/html/index.html

################
# CLANG STYLE
################

clangn:
	cp ../materials/linters/.clang-format .clang-format
	clang-format-18 -n $(SRCFILES) *.h
	rm -rf .clang-format

clangi:
	cp ../materials/linters/.clang-format .clang-format
	clang-format-18 -i $(SRCFILES) *.h
	rm -rf .clang-format

rebuild: clean all 

clean:
	-rm -rf *.o && rm -rf */*.o && rm -rf *.gcno
	-rm -rf *.a && rm -rf *.gcda
	-rm -rf *.info && rm -rf *.gcov
	-rm -rf ./tests/test && rm -rf ./gcov_report
	-rm -rf ./tests/test*
	-rm -rf ./report/
	-rm -rf tests/*.o tests/*.c
	-rm -rf gcov*
	-rm -rf a.out val debug minitest sani test

clear: clean

.PHONY: s21_matrix_oop.a test debug val sani minitest gcov_report