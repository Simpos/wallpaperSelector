#!/bin/bash

set -x 

gcc  main.c image_manager.c ui.c -Wextra -Wall -lraylib -lGL -lm -ldl -lrt -lX11 -o wallpaperSelector
