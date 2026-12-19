#!/bin/sh
if [ "$1" == "" ]; then
    echo "missing parameter sdl3 header filename"
    exit 1
fi
# LOL! ./clang_parser/parse_sdl $1 | grep $1 | sort -r | uniq > json/$1.json
./clang_parser/parse_sdl "$1" | grep "$1" | awk '!seen[$0]++' > "json/$1.json"
exit 0
