C = g++
CFLAGS = -Wall -Werror -Wextra -std=c++20 -lstdc++ #-g -Wno-unused-parameter -Wno-unused-variable # НЕ ЗАБЫТЬ УБРАТЬ!
SANIFLAGS = -g -O0 -fsanitize=leak -fsanitize=address -fsanitize=undefined -fsanitize=unreachable
VALFLAGS = --tool=memcheck --leak-check=yes --track-origins=yes -s
CHECKLIBS = $(shell pkg-config --libs check)
# CHECKLIBS = -lcheck_pic -pthread -lrt -lm -lsubunit
SRCFILES = $(wildcard core/s21_*.cpp) $(wildcard addon/s21_*.cpp)
OBJFILES = $(notdir $(SRCFILES:.cpp=.o))
SANIFILES = $(notdir $(SRCFILES:.cpp=_sani.o))
VALFILES = $(notdir $(SRCFILES:.cpp=_val.o))

# TESTFILES = $(wildcard tests/city.cpp)
MINITEST = minitest.cpp

all: s21_matrix.a

s21_matrix.a: $(OBJFILES)
	ar rc $@ $(OBJFILES)
	ranlib $@

%.o: core/%.cpp
	$(C) -c $(CFLAGS) $<

%.o: addon/%.cpp
	$(C) -c $(CFLAGS) $<

# target for vscode task - do not use manually
debug:
	$(C) -g $(CFLAGS) $(SRCFILES) $(MINITEST) -o debug

################
# SANITIZER
################

sani: $(SANIFILES)
	$(C) $(CFLAGS) $(SANIFLAGS) $(SANIFILES) $(TESTFILES) $(MINITEST) -o $@ && ./$@
# 	rm $@ $(SANIFILES)

%_sani.o: core/%.cpp
	$(C) -c $(CFLAGS) $(SANIFLAGS) -o $@ $<

%_sani.o: addon/%.cpp
	$(C) -c $(CFLAGS) $(SANIFLAGS) -o $@ $<

################
# VALGRIND
################

val: $(VALFILES)
	$(C) -g $(CFLAGS) $(VALFILES) $(TESTFILES) $(MINITEST) -o $@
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

test: clean test_create1 test_create2 tests/city.o s21_matrix.a
	$(C) tests/city.o s21_matrix.a $(CHECKLIBS) -o tests/$@
	./tests/$@

tests: test

test_create1: tests/city_create1.o
	$(C) $(CFLAGS) -c -D USE_FAKE_MALLOC core/s21_create_matrix.c -o s21_create_matrix1.o
	$(C) $< s21_create_matrix1.o $(CHECKLIBS) -o tests/$@
	./tests/$@
	@bash -c 'read -n 1 -s -p "Нажмите любую клавишу для продолжения..."'
	@echo

test_create2: tests/city_create2.o
	$(C) $(CFLAGS) -c -D USE_FAKE_CALLOC core/s21_create_matrix.c -o s21_create_matrix2.o
	$(C) $< s21_create_matrix2.o $(CHECKLIBS) -o tests/$@
	./tests/$@
	@bash -c 'read -n 1 -s -p "Нажмите любую клавишу для продолжения..."'
	@echo

tests/city.o: tests/city.c
	$(C) $(CFLAGS) -c $< -o $@

tests/city.c:
	checkmk clean_mode=1 tests/city.check > $@

tests/city_create1.o: tests/city_create1.c
	$(C) $(CFLAGS) -c $< -o $@

tests/city_create1.c:
	checkmk clean_mode=1 tests/city_create1.check > $@

tests/city_create2.o: tests/city_create2.c
	$(C) $(CFLAGS) -c $< -o $@

tests/city_create2.c:
	checkmk clean_mode=1 tests/city_create2.check > $@

################
# GCOV_REPORT
################

gcov_report: tests/city_create1.c tests/city_create2.c tests/city.c $(SRCFILES)
	mkdir -p gcov_report
	$(C) $(CFLAGS) --coverage -D USE_FAKE_MALLOC core/s21_create_matrix.c tests/city_create1.c -o gcov_report/s21_test_create1 $(CHECKLIBS)
	$(C) $(CFLAGS) --coverage -D USE_FAKE_CALLOC core/s21_create_matrix.c tests/city_create2.c -o gcov_report/s21_test_create2 $(CHECKLIBS)
	$(C) $(CFLAGS) --coverage $(SRCFILES) tests/city.c -o gcov_report/s21_test $(CHECKLIBS)
	cd gcov_report
	./gcov_report/s21_test_create1
	./gcov_report/s21_test_create2
	./gcov_report/s21_test
	gcov -l -p -c *.gcno
	-rm -rf s21_test-asd*
	gcovr -e "tests/*" --html --html-details -o gcov_report/gcov_report.html
	open gcov_report/gcov_report.html 

################
# CLANG STYLE
################

clangn:
	cp ../materials/linters/.clang-format .clang-format
	clang-format-18 -n $(SRCFILES) *.h */*.h
	rm -rf .clang-format

clangi:
	cp ../materials/linters/.clang-format .clang-format
	clang-format-18 -i $(SRCFILES) *.h */*.h
	rm -rf .clang-format

rebuild: clean all 

clean:
	-rm -rf *.o && rm -rf */*.o && rm -rf *.gcno
	-rm -rf *.a && rm -rf *.gcda
	-rm -rf *.info && rm -rf *.gcov
	-rm -rf ./tests/test && rm -rf ./gcov_report
	-rm -rf ./tests/test*
	-rm -rf ./report/
	-rm -rf s21_test
	-rm -rf tests/*.o tests/*.c
	-rm -rf gcov*
	-rm -rf a.out
	-rm -rf val
	-rm -rf debug
	-rm -rf gdb
	-rm -rf minitest
	-rm -rf sani

clear: clean

.PHONY: s21_matrix.a test debug val sani minitest