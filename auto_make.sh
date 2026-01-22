#!/bin/sh

# Check if an option was provided
if [ -z "$1" ]; then
    echo "Usage: $0 [n|c]"
    echo "  n : make + make flash"
    echo "  c : make clean + make + make flash"
    exit 1
fi

case "$1" in
    n)
        echo "Running: make"
        make || exit 1

        echo "Running: make flash"
        make flash
        ;;

    c)
        echo "Running: make clean"
        make clean || exit 1

        echo "Running: make"
        make || exit 1

        echo "Running: make flash"
        make flash
        ;;

    *)
        echo "Invalid option: $1"
        echo "Use:"
        echo "  n : make + make flash"
        echo "  c : make clean + make + make flash"
        exit 1
        ;;
esac

