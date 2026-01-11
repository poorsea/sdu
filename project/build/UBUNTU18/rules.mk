# supported
export SYSTEM_PLAT = ubuntu18

export SHELL			:= /bin/bash
export BASE_INSTALL_DIR		?= $(shell pwd)
export OBJ_DIR			:= $(BASE_INSTALL_DIR)/obj_$(SYSTEM_PLAT)
export LIB_DIR			?= $(BASE_INSTALL_DIR)/lib_$(SYSTEM_PLAT)
export SRC_DIR			:= $(BASE_INSTALL_DIR)/channel_manager

INC_DIR				:= $(BASE_INSTALL_DIR)/include_$(SYSTEM_PLAT)
HEAD_FILE_DIR := $(foreach incdir, $(HEAD_FILE_DIR), -I$(incdir))
INC_DIR += $(HEAD_FILE_DIR)
export INC_DIR

REVISION := $(USER)

export CC           := $(CROSS_COMPILE)gcc
export CXX          := $(CROSS_COMPILE)g++
export AR           := $(CROSS_COMPILE)ar
export STRIP        := $(CROSS_COMPILE)strip
export RANLIB       := $(CROSS_COMPILE)ranlib

export CFLAGS := -g -I. -I$(INC_DIR) $(SYSROOT_PATH) -DANDROID -DREVISION=$(REVISION) $(INCLUDES)
