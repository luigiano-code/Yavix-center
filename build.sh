#!/bin/bash
#gcc *.c -lSDL2 -lSDL2_image -lSDL2_ttf -g -Wall -Wextra -o game
#gcc *.c -g -Wall -Wextra -lSDL2 -lSDL2_image -lSDL2_ttf -o game
#gcc *.c -g -Wall -Wextra -o game \
#    -lSDL2 -lSDL2_image -lSDL2_ttf \
#    -Wl,-rpath,'$ORIGIN/lib'
gcc *.c -g -O0 -Wall -Wextra     -fsanitize=address,undefined     -fno-omit-frame-pointer     -o yavix-center     -lSDL2 -lSDL2_image -lSDL2_ttf     -Wl,-rpath,'$ORIGIN/lib'
./yavix-center
