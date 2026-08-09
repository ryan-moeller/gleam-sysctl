# Copyright (c) 2026 Ryan Moeller
# SPDX-License-Identifier: BSD-2-Clause

CC	=	cc
CXX	=	clang++23
LLVM_CONFIG	=	llvm-config23
#CFLAGS	=	-O2 -Wall -Werror -fPIC -std=c23
#CXXFLAGS=	-O2 -Wall -Werror -fPIC
CFLAGS	=	-O0 -g -Wall -Werror -fPIC -std=c23
CXXFLAGS=	-O0 -g -Wall -Werror -fPIC
LDFLAGS	=	-fuse-ld=mold

ERLANG	:=	erlang29
PREFIX	:=	/usr/local
ERLTOP	:=	$(PREFIX)/lib/$(ERLANG)
ERL_INCLUDE	:=	$(ERLTOP)/usr/include
ERL_LIB	:=	$(ERLTOP)/usr/lib
ERL_CFLAGS	=	-I$(ERL_INCLUDE)
ERL_LDFLAGS	=	-L$(ERL_LIB) -lei

NIF	=	priv/sysctl_ffi.so
NIF_SRC	=	src/sysctl_ffi.c
NIF_OBJ	=	$(NIF_SRC:.c=.o)

LLVM_CXXFLAGS	!=	$(LLVM_CONFIG) --cxxflags
LLVM_LDFLAGS	!=	$(LLVM_CONFIG) --ldflags
LLVM_LIBS	!=	$(LLVM_CONFIG) --libs --system-libs

GEN	=	gen
GEN_SRC	=	gen.cc
GEN_OBJ	=	$(GEN_SRC:.cc=.o)
GEN_LIBADD	=	-lclangTooling -lclang-cpp

GENERATOR	=	generator
GENERATOR_SRC	=	generator.c
GENERATOR_OBJ	=	$(GENERATOR_SRC:.c=.o)
GENERATED	=	src/sysctl/constants.gleam

all:	$(GENERATED) $(NIF)

$(GENERATED): $(GENERATOR)
	mkdir -p src/sysctl
	./$(GENERATOR) >$(GENERATED)

$(GENERATOR_SRC): $(GEN)
	./$(GEN) >$(GENERATOR_SRC)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NIF_OBJ): CFLAGS+=$(ERL_CFLAGS)

$(GEN_OBJ): $(GEN_SRC)
	$(CXX) $(CXXFLAGS) $(LLVM_CXXFLAGS) \
		-c $(GEN_SRC) -o $(GEN_OBJ)

$(GEN): $(GEN_OBJ)
	$(CXX) $(LLVM_LDFLAGS) $(LLVM_LIBS) $(GEN_LIBADD) \
		$(GEN_OBJ) -o $(GEN)

$(NIF): $(NIF_OBJ)
	mkdir -p priv
	$(CC) $(LDFLAGS) $(ERL_LDFLAGS) -shared \
		$(NIF_OBJ) -o $(NIF)

$(GENERATOR): $(GENERATOR_OBJ)
	$(CC) $(LDFLAGS) $(GENERATOR_OBJ) -o $(GENERATOR)

clean:
	rm -f $(GENERATED) $(GENERATOR_SRC)
	rm -f $(NIF_OBJ) $(GEN_OBJ) $(GENERATOR_OBJ)
	rm -f $(NIF) $(GEN) $(GENERATOR)

.PHONY: all clean
