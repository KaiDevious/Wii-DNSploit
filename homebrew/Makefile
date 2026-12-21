TARGET := boot
BUILD := build
SOURCES := .
DATA :=
INCLUDES :=

CFLAGS := -g -O2 -Wall -Wextra $(MACHDEP) $(INCLUDE)
CXXFLAGS := $(CFLAGS)
LDFLAGS := -g $(MACHDEP) -Wl,-Map,$(notdir $@).map
LIBS := -lfat -lwiiuse -lbte -logc -lm

include $(DEVKITPPC)/wii_rules
