#!/bin/bash

cmake --build build --target all --parallel $(nproc)
