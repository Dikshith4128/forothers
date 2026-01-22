#!/bin/bash

echo "Running cscope ..."
cscope -Rbqk
if [ $? -ne 0 ]; then
    echo "cscope failed"
    exit 1
fi
echo "cscope completed"

echo "Running ctags ..."
ctags -R .
if [ $? -ne 0 ]; then
    echo "ctags failed"
    exit 1
fi
echo "ctags completed"

echo "All done!"

