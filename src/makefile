TARGET= 3DViewer
CC= gcc
CFLAGS= -Wall -Werror -Wextra -std=c11 -pedantic -g
SOURCES= *.c
OBJECTS=$(SOURCES:.c=.o)
OS= $(shell uname)
TEST_FILES= tests/*.c


ifeq ($(OS), Darwin)
	TEST_FLAGS=-lcheck
else
	TEST_FLAGS=-pthread -lcheck_pic -pthread -lrt -lm -lsubunit
endif

all: uninstall install gcov_report dvi dist

install: del_new_dir
	cd cpp && qmake6 && make && make clean && rm Makefile && cd ../ && mv cpp/$(TARGET) build/

uninstall:
	rm -rf build

test: clean $(TARGET).a
	$(CC) $(CFLAGS)  $(SOURCES) $(TEST_FILES) -o test -g $(TEST_FLAGS)
	@./test

add_coverage_flag:
	$(eval CFLAGS += --coverage)

gcov_report: add_coverage_flag tests
	$(CC) $(CFLAGS)  $(SOURCES) $(TEST_FILES) -o test -g $(TEST_FLAGS)
	./test
	lcov -t "test" -o test.info -c -d . 
	genhtml -o report test.info
	
ifeq ($(OS), Darwin)
	open report/index.html
else
	open ./report/index.html
endif

clean:
	rm -rf *.a *.so *.out *.o report *.gc* *.info *.txt test *.gch *.pdf *.tar view/*.o
	rm -rf  *.html *.css test.info test.dSYM report temp_obj.obj


dist:
	rm -rf dist.tar
	tar  -cvzf dist.tar build/$(TARGET)

$(TARGET).a: clean
	$(CC) $(CFLAGS) $(SOURCES) -c 
	ar rc $(TARGET).a *.o
	ranlib $(TARGET).a

del_new_dir:
	rm -rf build
	mkdir build

rebuild:
	make clean
	make all

check: test
	cppcheck --enable=all --suppress=missingIncludeSystem --inconclusive --check-config $(SOURCES) *.c *.h
ifeq ($(OS), Darwin)
	leaks --atExit -- ./test
else
	CK_FORK=no valgrind --vgdb=no --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose ./test
endif

