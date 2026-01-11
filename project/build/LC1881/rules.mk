# supported
export SYSTEM_PLAT         					= lc1881

#依赖相机中定义的 HISI_SDK_PLATFORM
ifeq ($(HISI_SDK_PLATFORM), HI3559V200)
SYSTEM_PLAT = hisi_3559v200
endif

ifeq ($(HISI_SDK_PLATFORM), A810V2010)
SYSTEM_PLAT = hisi_a810
endif

ifeq ($(HISI_SDK_PLATFORM), A810V2021)
SYSTEM_PLAT = hisi_a810
endif

export SHELL			:= /bin/bash
export BASE_INSTALL_DIR		?= $(shell pwd)
export OBJ_DIR			:= $(BASE_INSTALL_DIR)/obj_$(SYSTEM_PLAT)
export LIB_DIR			?= $(BASE_INSTALL_DIR)/lib_$(SYSTEM_PLAT)
export SRC_DIR			:= $(BASE_INSTALL_DIR)/channel_manager
#export LIBSRC_DIR		:= $(BASE_INSTALL_DIR)/src/libs
#export THIRD_DIR            	:= $(BASE_INSTALL_DIR)/third-party
#export LWIP			:= $(BASE_INSTALL_DIR)/third-party/modules/lwip

INC_DIR				:= $(BASE_INSTALL_DIR)/include_$(SYSTEM_PLAT)
#HEAD_FILE_DIR = $(shell find $(LIBSRC_DIR) -name "include
HEAD_FILE_DIR := $(foreach incdir, $(HEAD_FILE_DIR), -I$(incdir))
INC_DIR += $(HEAD_FILE_DIR)
INC_DIR += -I$(BASE_INSTALL_DIR)/src/libs/gadget/include/mempool
export INC_DIR

ifeq ($(SYSTEM_PLAT), ZTE)
	export HOST		?= arm-buildroot-linux-uclibcgnueabi
	export CROSS_COMPILE	?= arm-buildroot-linux-uclibcgnueabi-
else ifeq ($(SYSTEM_PLAT), H2)
	export HOST		?= aarch64-linux-gnu
	export CROSS_COMPILE	?= aarch64-linux-gnu-
else ifeq ($(SYSTEM_PLAT), lc1881_lite)
	export HOST				?= aarch64-linux-android
	export CROSS_COMPILE	?= aarch64-linux-android-
	#export SYSROOT_PATH 	?= --sysroot=/home/r21151/evolite/lc1881_220108/LC1881/prebuilts/ndk/9/platforms/android-21/arch-arm64
	export SYSROOT_PATH 	?= --sysroot=$(BASE_INSTALL_DIR)/../../../../prebuilts/ndk/9/platforms/android-21/arch-arm64
else ifeq ($(SYSTEM_PLAT), lc1881_nano)
	export HOST				?= aarch64-linux-android
	export CROSS_COMPILE	?= aarch64-linux-android-
	#export SYSROOT_PATH 	?= --sysroot=/home/r21151/evolite/lc1881_220108/LC1881/prebuilts/ndk/9/platforms/android-21/arch-arm64
	export SYSROOT_PATH 	?= --sysroot=$(BASE_INSTALL_DIR)/../../../../prebuilts/ndk/9/platforms/android-21/arch-arm64
else ifeq ($(SYSTEM_PLAT), lc1881)
#	export PATH 			:=$(PATH):/opt/lc1881/tools/arm64-v8a/bin
	export PATH				:=$(PATH):/opt/toolchain/LC1881/arm64-v8a/bin
	export HOST				?= aarch64-linux-android
	export CROSS_COMPILE	?= aarch64-linux-android-
#	export SYSROOT_PATH 	?= --sysroot=/opt/lc1881/prebuilts/ndk/9/platforms/android-21/arch-arm64
	export SYSROOT_PATH		?= --sysroot=/opt/toolchain/android-ndk-r13b/platforms/android-21/arch-arm64
else ifeq ($(SYSTEM_PLAT), hisi_a810)
	export HOST		?= aarch64-mix210-linux
	export CROSS_COMPILE	?= aarch64-mix210-linux-
else ifeq ($(SYSTEM_PLAT), hia810_adv)
	export HOST		?= aarch64-mix210-linux
	export CROSS_COMPILE	?= aarch64-mix210-linux-
else ifeq ($(SYSTEM_PLAT), hisi_3559v200)
	export HOST		?= arm-himix410-linux
	export CROSS_COMPILE	?= arm-himix410-linux-
else ifeq ($(SYSTEM_PLAT), lc1881_advance)
        export HOST             ?= aarch64-linux-android
        export CROSS_COMPILE    ?= aarch64-linux-android-
#       export SYSROOT_PATH    ?= --sysroot=/home/r21151/evolite/lc1881_220108/LC1881/prebuilts/ndk/9/platforms/android-21/arch-arm64
        export SYSROOT_PATH     ?= --sysroot=$(BASE_INSTALL_DIR)/../../../../prebuilts/ndk/9/platforms/android-21/arch-arm64
else ifeq ($(SYSTEM_PLAT), qcom8450)
	export PATH             :=$(PATH):/opt/android-ndk-r24/toolchains/llvm/prebuilt/linux-x86_64/bin/
	export HOST             ?= aarch64-linux-android28
	export CROSS_COMPILE    ?= aarch64-linux-android28-
	export SYSROOT_PATH     ?= --sysroot=/opt/android-ndk-r24/toolchains/llvm/prebuilt/linux-x86_64/sysroot
else ifeq ($(SYSTEM_PLAT), qcom8475)
	export PATH             :=$(PATH):/opt/android-ndk-r24/toolchains/llvm/prebuilt/linux-x86_64/bin/
	export HOST             ?= aarch64-linux-android28
	export CROSS_COMPILE    ?= aarch64-linux-android28-
	export SYSROOT_PATH     ?= --sysroot=/opt/android-ndk-r24/toolchains/llvm/prebuilt/linux-x86_64/sysroot
endif

REVISION := $(USER)

ifeq ($(SYSTEM_PLAT), qcom8475)

	export CC           := $(CROSS_COMPILE)clang
	export CXX          := $(CROSS_COMPILE)clang++
	export AR           := llvm-ar
	export STRIP        := llvm-strip
	export RANLIB       := llvm-ranlib
	export LINK         := llvm-link
	export NM           := llvm-nm
	export OBJDUMP      := llvm-objdump

else

	export CC           := $(CROSS_COMPILE)gcc
	export CXX          := $(CROSS_COMPILE)g++
	export AR           := $(CROSS_COMPILE)ar
	export STRIP        := $(CROSS_COMPILE)strip
	export RANLIB       := $(CROSS_COMPILE)ranlib

endif

export CFLAGS := -g -I. -I$(INC_DIR) $(SYSROOT_PATH) -DANDROID -DREVISION=$(REVISION) $(INCLUDES)

