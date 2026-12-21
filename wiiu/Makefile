ifeq ($(strip $(DEVKITPRO)),)
$(error DEVKITPRO is not set; install devkitPro and the Wii U development packages)
endif

TARGET := simpsons-wiiu
BUILD := build
SOURCES := src
DATA := data
INCLUDES := include

CXXFLAGS += -std=gnu++17 -Wall -Wextra

include $(DEVKITPRO)/wut/share/wut_rules
