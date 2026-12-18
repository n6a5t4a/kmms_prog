FILE_TO_COMPILE="mario_oop.cpp"
FILE_NAME="mario_oop"
DIRECTORY="bin"

FULL_PATH="$DIRECTORY/$FILE_NAME"

mkdir -p "$DIRECTORY"

clang++ "$FILE_TO_COMPILE" -o "$FULL_PATH" --std=c++23 -Wall -Wextra -lncurses