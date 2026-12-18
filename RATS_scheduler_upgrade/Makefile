CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -Iinclude
SRC = $(wildcard src/*.c)
CORE = $(filter-out src/main.c,$(SRC))
all: rats
rats: $(SRC) $(wildcard include/*.h)
	$(CC) $(CFLAGS) $(SRC) -o $@
test: tests/test_rats tests/test_graph tests/test_route_scheduler
	./tests/test_rats
	./tests/test_graph
	./tests/test_route_scheduler
tests/test_rats: tests/test_rats.c $(CORE) $(wildcard include/*.h)
	$(CC) $(CFLAGS) tests/test_rats.c $(CORE) -o $@
tests/test_graph: tests/test_graph.c $(CORE) $(wildcard include/*.h)
	$(CC) $(CFLAGS) tests/test_graph.c $(CORE) -o $@
tests/test_route_scheduler: tests/test_route_scheduler.c $(CORE) $(wildcard include/*.h)
	$(CC) $(CFLAGS) tests/test_route_scheduler.c $(CORE) -o $@
clean:
	rm -f rats tests/test_rats tests/test_graph tests/test_route_scheduler
.PHONY: all test clean
