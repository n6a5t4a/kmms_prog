FILE_TO_COMPILE="mario_origin.cpp"
FILE_NAME="out"
DIRECTORY="bin"

FULL_PATH="$DIRECTORY/$FILE_NAME"

mkdir -p "$DIRECTORY"

clang++ "$FILE_TO_COMPILE" -o "$FULL_PATH" --std=c++23 -Wall -Wextra -lncurses