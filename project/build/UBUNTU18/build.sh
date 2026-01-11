#! /bin/bash

BUILD=$PWD/output
TARGET=$1

export CROSS_COMPILE=${TARGET}-
export STAGING=$BUILD/staging

PROJDIR=$PWD/../../../
MODULES=${PROJDIR}/modules
APPLICATIONS=${PROJDIR}/channel_manager
TOOLSDIR=${PROJDIR}/tools

REVISION="\\\"$USER\\\""

export CFLAGS="-Wall -I$STAGING/include ${SYSROOT_PATH} -DANDROID -DREVISION=$REVISION -DUSB_ROLE_SWITCH -DUSB_HUB_REVERSE -DACCESSORY_CHARGE_APPLE -DLINUX_TEST"
export LDFLAGS=-L$STAGING/lib

mkdir $BUILD 2> /dev/null
mkdir -p $STAGING/include 2> /dev/null
mkdir -p $STAGING/lib 2> /dev/null
mkdir -p $STAGING/bin 2> /dev/null

function make_libevent() {
    if [ ! -d "$BUILD/libevent" ]; then
        pushd $MODULES/libevent
        autoreconf -ivf
        popd

        mkdir $BUILD/libevent 2> /dev/null
        pushd $BUILD/libevent
        $MODULES/libevent/configure --prefix=$STAGING --build=$MACHTYPE --host=$TARGET --disable-shared --disable-openssl --disable-samples --disable-libevent-regress
        make && make install
        popd
    fi
}

function make_logcollector() {
    mkdir $BUILD/channel_manager 2> /dev/null

    pushd $BUILD/channel_manager
    cmake $APPLICATIONS && make -j20
    \cp $BUILD/channel_manager/ChannelManager $STAGING
    popd
}

make_libevent
make_logcollector
