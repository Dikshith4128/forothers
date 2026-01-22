#!/bin/bash

ELF="$1"

[ -z "$ELF" ] && exit 0
[ ! -f "$ELF" ] && exit 0

# find assert call addresses
ADDRS=$(arm-none-eabi-objdump -d "$ELF" | grep "__assert" | awk '{print $1}' | sed 's/://')

# silent success
[ -z "$ADDRS" ] && exit 0

# ERROR PATH ONLY
echo "❌ ERROR: Assert code present in firmware"
echo

for ADDR in $ADDRS; do
    SRC=$(arm-none-eabi-addr2line -f -C -e "$ELF" "0x$ADDR")
    echo "0x$ADDR -> $SRC"
done

exit 1

