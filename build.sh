#!/bin/bash

PACKAGE_NAME="ChannelManager"
PACKAGE_VER="V1.0.2.1"
PACKAGE_ROOT="./project/package"
BUILD_ROOT="./project/build"
BUILD_TIME=$(date "+%Y%m%d%H%M%S")

PLATFORM_UBUNTU18="UBUNTU18"
PLATFORM_LC1881="LC1881"
PLATFORM_SM8475="SM8475"

PRODUCT_MODELX="ModelX"
PRODUCT_CONTROL="Control"
PRODUCT_NEST="Nest"
PRODUCT_LINUX="Linux"

PACKAGE_A660="A660"
PACKAGE_LC1881="LC1881"
PACKAGE_SM8475="SM8475"
PACKAGE_UBUNTU18="UBUNTU18"

function make_and_package() {
    ## make.
    make -C $BUILD_ROOT/$3

    ## prepare package
    PACKAGE_DIR=$PACKAGE_ROOT/$1_$2/$PACKAGE_NAME
    rm -rf $PACKAGE_DIR
    mkdir -p $PACKAGE_DIR/bin
    \cp $BUILD_ROOT/$3/output/staging/$PACKAGE_NAME $PACKAGE_DIR/bin
    \cp $PACKAGE_ROOT/init/* $PACKAGE_DIR
    \cp -r $PACKAGE_ROOT/etc $PACKAGE_DIR

    chmod a+x $PACKAGE_DIR/bin/$PACKAGE_NAME

    ## version.yaml
    echo "Service: $PACKAGE_NAME" >> $PACKAGE_DIR/version.yaml
    echo "Version: $PACKAGE_VER" >> $PACKAGE_DIR/version.yaml
    echo "BuildTime: $BUILD_TIME" >> $PACKAGE_DIR/version.yaml
    md5=`md5sum $PACKAGE_DIR/bin/$PACKAGE_NAME | awk '{ print $1 }'`
    echo "Md5sum: $md5" >> $PACKAGE_DIR/version.yaml

    ## bash dir.
    if [ x"$1" == x"$PRODUCT_LINUX" ] || [ x"$2" == x"$PACKAGE_A810" ]; then
        sed -ri 's/system\/bin\/sh/bin\/sh/' $PACKAGE_DIR/start.sh
        sed -ri 's/system\/bin\/sh/bin\/sh/' $PACKAGE_DIR/stop.sh
    fi

    ## tar
    pushd $PACKAGE_ROOT/$1_$2
    rm -f ../$1.$PACKAGE_NAME.$2-*
    zip -rq ../$1.$PACKAGE_NAME.$2-$PACKAGE_VER-$BUILD_TIME.pkg ./$PACKAGE_NAME
    if [ -f "../$1.$PACKAGE_NAME.$2-$PACKAGE_VER-$BUILD_TIME.pkg" ]; then
        echo "Build Success: $PACKAGE_ROOT/$1.$PACKAGE_NAME.$2-$PACKAGE_VER-$BUILD_TIME.pkg"
    fi
    popd
}

if [ "$2" != "" ]; then
    PACKAGE_VER=$2
fi

if [ x"$1" == x"linux" ]; then
    echo "bulid linux product($PACKAGE_UBUNTU18)"

    make_and_package $PRODUCT_LINUX $PACKAGE_UBUNTU18 $PLATFORM_UBUNTU18

elif [ x"$1" == x"modelx" ]; then
    echo "build modelx product($PACKAGE_LC1881, $PACKAGE_SM8475)"

    make_and_package $PRODUCT_MODELX $PACKAGE_LC1881 $PLATFORM_LC1881
    make_and_package $PRODUCT_MODELX $PACKAGE_SM8475 $PLATFORM_SM8475

elif [ x"$1" == x"control" ]; then
    echo "build control product($PACKAGE_LC1881)"
    #echo "build control product($PACKAGE_LC1881, $PACKAGE_A660)"

    make_and_package $PRODUCT_CONTROL $PACKAGE_LC1881 $PLATFORM_LC1881
    #make_and_package $PRODUCT_CONTROL $PACKAGE_A660 $PLATFORM_SM8475

elif [ x"$1" == x"nest" ]; then
    echo "build nest product($PACKAGE_LC1881)"

    make_and_package $PRODUCT_NEST $PACKAGE_LC1881 $PLATFORM_LC1881

else
    echo ""
    echo "Usage:"
    echo "  command: ./build.sh product [version]"
    echo "  product: linux | control"
    #echo "  product: linux | modelx | control | nest"
    echo ""

fi
