#!/bin/sh
if [ "$1" == "" ]; then
    echo "missing parameter sdl3 header filename"
    exit 1
fi
../../demo/DreiZehnDemo scripts/main.13 $1 $2 $3
