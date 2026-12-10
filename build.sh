#!/bin/bash

echo "Building..."
clang++ pong.cpp -o pong -lsfml-system -lsfml-graphics -lsfml-window && echo "Build success!"
