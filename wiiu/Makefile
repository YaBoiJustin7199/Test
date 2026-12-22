ifeq ($(strip $(DEVKITPRO)),)
$(error DEVKITPRO is not set; install devkitPro and the Wii U development packages)
endif

TARGET := simpsons-wiiu
BUILD := build
SOURCES := src
DATA := data
INCLUDES := include
INCLUDES += ../simpsons/src
INCLUDES += ../tools/rexglue-sdk/include

CXXFLAGS += -std=gnu++23 -Wall -Wextra

include $(DEVKITPRO)/wut/share/wut_rules
