# Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
# SPDX-License-Identifier: ISC

#!/bin/bash

# Function to compile the ccsp binary
compile_ccsp() {
    echo "Compiling ccsp binary..."

    # Update Makefile.am for ccsp
    sed -i 's/^SUBDIRS += .*/SUBDIRS += ccsp test_app/' source/Makefile.am

    libtoolize
    autoheader
    aclocal
    autoconf
    automake --add-missing
    ./configure
    make
    echo "Execution Done!"
}

# Function to compile the test_app binary
compile_test_app() {
    echo "Compiling test_app binary..."

    cp source/Makefile.am source/Makefile.am.bak

    # Update Makefile.am for test_app
    sed -i 's/^SUBDIRS += .*/SUBDIRS += test_app/' source/Makefile.am

    libtoolize
    autoheader
    aclocal
    autoconf
    automake --add-missing
    ./configure
    make
    # Restore the original Makefile.am
    mv source/Makefile.am.bak source/Makefile.am

    echo "Execution Done!"
}

# Function to display help
display_help() {
    echo "Usage: $0 {ccsp|test_app|help}"
    echo
    echo "Arguments:"
    echo "  ccsp       Compile the ccsp binary"
    echo "  test_app   Compile the test_app binary"
    echo "  help       Display this help message"
}

# Check the input argument
case "$1" in
    ccsp)
        compile_ccsp
        ;;
    test_app)
        compile_test_app
        ;;
    help)
        display_help
        ;;
    *)
        echo "Invalid argument: $1"
        display_help
        exit 1
        ;;
esac

