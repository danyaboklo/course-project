CXX ?= g++
CXXFLAGS ?= -std=c++20 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS += -Iapp/cpp/include
CORE = app/cpp/src/Model.cpp app/cpp/src/Json.cpp app/cpp/src/Application.cpp
HEADERS = $(wildcard app/cpp/include/*.hpp)
ifeq ($(OS),Windows_NT)
    LDLIBS += -lws2_32
    EXE = .exe
endif
.PHONY: all assets test clean
all: assets
assets: build/geneapp$(EXE)
	cp -r app/web build/
build/geneapp$(EXE): $(CORE) app/cpp/src/main.cpp app/cpp/src/HttpServer.cpp $(HEADERS)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(filter %.cpp,$^) -o $@ $(LDLIBS)
build/geneapp_tests$(EXE): $(CORE) app/cpp/tests/test_model.cpp $(HEADERS)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(filter %.cpp,$^) -o $@
test: build/geneapp_tests$(EXE)
	./build/geneapp_tests$(EXE)
clean:
	rm -rf build
