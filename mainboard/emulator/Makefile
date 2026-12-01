# use : make pdincludepath=/path/to/pure-data/src/
#
# The following command will build the external and install the distributable
# files into a subdirectory called build/moonlib :
#
# make install pdincludepath=../pure-data/src/ objectsdir=./build

FWPATH = ../mainboard_fw

#cflags = -std=c++17 -I. -I$(PONGLIB) -I$(PONGLIB)/hw -I$(PONGLIB)/game -g -Wall -Wno-unused-parameter
cflags = -std=c++17 -I. -g -Wall -Wno-unused-parameter -I. -DFWPATH="$(FWPATH)"
lib.name = mainboard_emul

mainboard_emul.class.sources = mainboard_emul.cpp pico.cpp

PDLIBBUILDER_DIR ?= .
include $(PDLIBBUILDER_DIR)/Makefile.pdlibbuilder

