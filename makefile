CC = gcc
CXX = g++


GCCFLAGS := -Wall
CXXFLAGS := $(GCCFLAGS) -std=c++2a
CFLAGS := $(GCCFLAGS) -std=c99
TARGET ?= main

INCLUDE := #-IC:/Users/user/Downloads
LDFLAGS := #-static
LDPATH := #-LC:/Users/user/Downloads/libpng
LDLIBS := #-lpng

.SUFFIXES:
MAKEFLAGS += -r --no-print-directory

MAKEFILE := $(lastword $(MAKEFILE_LIST))

rwildcard = $(wildcard $1/$2)$(foreach dir,$(wildcard $1/*),$(call rwildcard,$(dir),$2))
rwildcard2 = $(wildcard $1/$2 $1/$3)$(foreach dir,$(wildcard $1/*),$(call rwildcard2,$(dir),$2,$3))
cdir = $(patsubst %/,%,$(dir $1))
mkdirn = $(if $(wildcard $(call cdir,$1)),,mkdir "$(call cdir,$1)")

#find all source c/cpp files
SOURCES := $(call rwildcard2,src,*.c,*.cpp)

#make object file paths
OBJECTS := $(patsubst src/%,obj/%,$(patsubst %.c,%.o,$(patsubst %.cpp,%.o,$(SOURCES))))

#make dependence file paths
DEPENDS := $(patsubst %.o,%.d,$(OBJECTS))



ifndef MODE
.PHONY: all
.SILENT: all
all: $(DEPENDS)
	make MODE=1

#generate dependence files from c/cpp sources
.SILENT: $(DEPENDS)
obj/%.d : src/%.c
	echo generating $@ from $?
	$(call mkdirn,$@)
	$(CC) -MM $< -MF $@ -MQ $(patsubst %.d,%.o,$@)

obj/%.d : src/%.cpp
	echo generating $@ from $?
	$(call mkdirn,$@)
	$(CXX) -MM $< -MF $@ -MQ $(patsubst %.d,%.o,$@)
else ifeq ($(MODE),1)

#compile executable file
.SILENT: $(TARGET)
$(TARGET) : $(OBJECTS) $(MAKEFILE)
	echo compiling $(TARGET) from $(OBJECTS)
	$(CXX) $(LDFLAGS) $(OBJECTS) -o $(TARGET) $(LDPATH) $(LDLIBS)
	echo compilation complete


#compile object files from c/cpp sources
.SILENT: $(OBJECTS)
obj/%.o : src/%.c $(MAKEFILE)
	echo compiling $< to $@
	$(call mkdirn,$@)
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

obj/%.o : src/%.cpp $(MAKEFILE)
	echo compiling $< to $@
	$(call mkdirn,$@)
	$(CXX) $(CXXFLAGS) $(INCLUDE) -c $< -o $@

include $(DEPENDS)

endif