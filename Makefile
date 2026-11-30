CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Icore
CATCH2 = $(shell pkg-config --cflags --libs catch2)
SRC = $(wildcard core/*.cpp)
TESTS = $(wildcard tests/*_test.cpp)

.PHONY: test coverage benchmark lint clean demo check

test:
	mkdir -p build
	find build -name '*.gcda' -delete
	$(CXX) $(CXXFLAGS) -O0 -g --coverage $(SRC) tests/main.cpp $(TESTS) -o build/tests $(CATCH2)
	./build/tests
	cd go && go test ./tests

coverage: test
	lcov --capture --directory build --branch-coverage --output-file build/coverage.info
	lcov --extract build/coverage.info "*/core/*" --branch-coverage --output-file build/core-coverage.info
	genhtml build/core-coverage.info --branch-coverage --fail-under-lines 85 --output-directory build/cpp-coverage
	cd go && go test ./tests -coverpkg=./core -coverprofile=../build/go-coverage.out
	cd go && go tool cover -html=../build/go-coverage.out -o ../build/go-coverage.html
	cd go && go tool cover -func=../build/go-coverage.out | awk '{ print } /total:/ { sub(/%/, "", $$3); if ($$3+0 >= 85) ok=1 } END { exit !ok }'

benchmark:
	mkdir -p build
	$(CXX) $(CXXFLAGS) -O2 $(SRC) tests/main.cpp benchmarks/benchmark.cpp -o build/benchmark $(CATCH2)
	./build/benchmark
	cd go && go test ./benchmarks -run '^$$' -bench . -benchmem

lint:
	cppcheck --enable=warning,performance,portability --error-exitcode=1 --std=c++17 -Icore core
	cd go && go vet ./...
	cd go && staticcheck ./...

clean:
	rm -rf build data

demo:
	mkdir -p build data/cpp data/go
	$(CXX) $(CXXFLAGS) $(SRC) demo/main.cpp -o build/demo
	./build/demo
	cd go && go run ./demo

check:
	$(CXX) $(CXXFLAGS) -Werror -fsyntax-only $(SRC) demo/main.cpp
	cd go && go build ./core ./demo
	cd go && go vet ./core ./demo ./benchmarks
