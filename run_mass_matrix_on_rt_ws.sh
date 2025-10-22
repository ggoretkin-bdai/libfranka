#!/bin/bash
set -e

# RAI: Bump common submodule's CMake minimum version from 3.0.2 to 3.10
sed -i 's/cmake_minimum_required(VERSION 3\.0\.2)/cmake_minimum_required(VERSION 3.10)/' common/CMakeLists.txt

echo "Building Debian package locally..."
cd /home/ggoretkin/repos/libfranka/build
make -j$(nproc)
make package

echo "Finding the generated .deb package..."
DEB_FILE=$(ls libfranka*.deb | head -1)
echo "Found package: $DEB_FILE"

echo "Copying package and Poco libraries to rt_ws..."
scp "$DEB_FILE" rt_ws:/tmp/
scp /lib/x86_64-linux-gnu/libPocoNet.so.80 /lib/x86_64-linux-gnu/libPocoFoundation.so.80 rt_ws:/tmp/

echo "Extracting package on rt_ws..."
ssh rt_ws "cd /tmp && dpkg-deb -x $DEB_FILE libfranka_install"

echo "Running mass matrix calculation on rt_ws..."
ssh rt_ws "LD_LIBRARY_PATH=/tmp/libfranka_install/usr/lib:/tmp /tmp/libfranka_install/usr/bin/print_mass_matrix"
