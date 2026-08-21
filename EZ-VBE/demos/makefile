#C = gcc
#CXX = gxx
#CFLAGS = -O3 -Wall -mprobe
#
#.SUFFIXES : .exe .cpp .c .o
#
#OBJS = vbe.o
#
#all: plot.exe hmoire.exe plot16.exe
#
#.c.exe : $(OBJS) 
#	$(C) -o $@ $*.c $(OBJS) -O3
#.cpp.exe : $(OBJS)
#	$(CXX) -o $@ $*.cpp $(OBJS) -O3
#
#.c.o : %.o
#	$(C) $(CFLAGS) -c $*.c
#.cpp.o :
#	$(CXX) $(CFLAGS) -c $*.cpp
#

#TRG=concor

CC = gcc
CCXX = gxx
CFLAGS	= -O3 -Wall -g
#LDFLAGS = -lm

.SUFFIXES:
.SUFFIXES: .exe .o .c .cpp

.c.exe:
	$(CC) -o $@ $^  $(CFLAGS)

.o.exe:
	$(CC) -o $@ $< $(LDFLAGS) $(OBJS)

.cpp.o:
	$(CCXX) -c $< $(CPPFLAGS)

OBJS    = ../supio.o ../vbecore.o ../vbeint.o ../gfxio.o ../gfxdraw.o ../gfximage.o

ALL =	comet.exe\
	comet2.exe\
	cometx.exe\
	light.exe\
	line.exe\
	flow.exe\
	linewave.exe\
	linewave2.exe\
	linewarp.exe\
	sinepuls.exe\
	hmoire.exe\
	glow.exe\
	pixie.exe\
	lights.exe


all: $(ALL)

$(ALL:.exe=.o):  $(OBJS)
