#!/bin/bash

TOOLCHAIN="${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
if [[ -z "${VCPKG_ROOT}" ]]; then
    echo "VCPKG_ROOT is not set. Please set it to the root of your vcpkg installation."
    exit 1
fi

cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="${TOOLCHAIN}" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
