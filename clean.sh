#! /bin/bash

PACKAGE_NAME="ChannelManager"

rm -vrf ./project/build/*/output
rm -vrf ./project/package/$PACKAGE_NAME
rm -vf ./project/package/*.tar.gz
rm -vf ./project/package/*.zip
rm -vf ./project/package/*.pkg
