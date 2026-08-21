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
CFLAGS	= -O3 -Wall
LDFLAGS = #-lmath

.SUFFIXES:
.SUFFIXES: .exe .o .c .cpp

.c.exe:
	$(CC) -o $@ $^  $(CFLAGS)

.o.exe:
	$(CC) -o $@ $< $(LDFLAGS) $(OBJS)

.cpp.o:
	$(CC) -c $< $(CPPFLAGS)

OBJS    = supio.o vbecore.o vbeint.o gfxio.o gfxdraw.o gfximage.o

ALL =   getmode.exe\
        setmode.exe\
        vbeinfo.exe\
        vbeinfo2.exe\
        fps.exe\
        test.exe

all: $(ALL)

$(ALL:.exe=.o):  $(OBJS)
