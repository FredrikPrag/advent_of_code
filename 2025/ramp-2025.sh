#!/bin/bash
# /home/grisen/projects/advent_of_code/2025/ramp-2025.sh

##### SETTINGS #####
BUILD_ALL="0"
RUN_ALL="0"
ROOT_DIR="$HOME/projects/advent_of_code/2025"
FRALLFILES_DIR="$HOME/programming/c"

# Building specific ones
# All c
BUILD_FRALLFILES="1"
BUILD_6="0"
BUILD_7="0"
BUILD_8="0"
BUILD_9="1"

# Running specific ones
# Start of Python
RUN_1="0"
RUN_2="0"
RUN_3="0"
RUN_4="0"
RUN_5="0"
# Start of c
RUN_6="0"
RUN_7="0"
RUN_8="0"
RUN_9="1"

##### START #####
echo "ramp started for advent of code 2025"
TEMP_VAR=""

# Building frallfiles
if [[ "$BUILD_ALL" == 1 ]] || [[ "$BUILD_FRALLFILES" == 1 ]]; then
    echo ""
    echo "Building frallfiles"
    mkdir -p "$ROOT_DIR"/build
    gcc -c -o "$ROOT_DIR"/build/frallfiles.o "$FRALLFILES_DIR"/frallfiles.c || exit
    gcc -c -o "$ROOT_DIR"/build/frallfiles_matrixprint.o "$FRALLFILES_DIR"/frallfiles_matrixprint.c || exit
fi

# Runnig aoc1
if [[ "$RUN_ALL" == 1 ]] || [[ "$RUN_1" == 1 ]]; then
    # 11
    echo "Running aoc11"
    cd "$ROOT_DIR"/01 || exit
    TEMP_VAR="$(python3 "$ROOT_DIR"/01/aoc_1_1.py)"
    echo "$TEMP_VAR"
    # 12
    echo "Running aoc12"
    TEMP_VAR="$(python3 "$ROOT_DIR"/01/aoc_1_2.py)"
    echo "$TEMP_VAR"
fi

# Runnig aoc2
if [[ "$RUN_ALL" == 1 ]] || [[ "$RUN_2" == 1 ]]; then
    echo ""
    echo "Running aoc21"
    cd "$ROOT_DIR"/02 || exit
    TEMP_VAR="$(python3 "$ROOT_DIR"/02/aoc21_elf_double_id_1.py)"
    echo "$TEMP_VAR"
    echo "Running aoc22"
    TEMP_VAR="$(python3 "$ROOT_DIR"/02/aoc22_elf_sequence_id.py)"
    echo "$TEMP_VAR"
fi

# Runnig aoc3
if [[ "$RUN_ALL" == 1 ]] || [[ "$RUN_3" == 1 ]]; then
    echo ""
    echo "Running aoc31"
    cd "$ROOT_DIR"/03 || exit
    TEMP_VAR="$(python3 "$ROOT_DIR"/03/aoc31_joltage.py)"
    echo "$TEMP_VAR"
    echo "Running aoc32"
    TEMP_VAR="$(python3 "$ROOT_DIR"/03/aoc32_joltage.py)"
    echo "$TEMP_VAR"
fi

# Runnig aoc4
if [[ "$RUN_ALL" == 1 ]] || [[ "$RUN_4" == 1 ]]; then
    echo ""
    echo "Running aoc41"
    cd "$ROOT_DIR"/04 || exit
    TEMP_VAR="$(python3 "$ROOT_DIR"/04/aoc41_haybales.py)"
    echo "$TEMP_VAR"
    echo "Running aoc42"
    TEMP_VAR="$(python3 "$ROOT_DIR"/04/aoc42_haybales.py)"
    echo "$TEMP_VAR"
fi

# Runnig aoc5
if [[ "$RUN_ALL" == 1 ]] || [[ "$RUN_5" == 1 ]]; then
    echo ""
    echo "Running aoc51"
    cd "$ROOT_DIR"/05 || exit
    TEMP_VAR="$(python3 "$ROOT_DIR"/05/aoc51_spoiled_two.py)"
    echo "$TEMP_VAR"
    echo "There is no finished aoc52"
fi

# Building aoc6
if [[ "$BUILD_ALL" == 1 ]] || [[ "$BUILD_6" == 1 ]]; then
    echo ""
    echo "aoc61 is baked in aoc62"
    echo "Building aoc62"
    mkdir -p "$ROOT_DIR"/06/build
    cd "$ROOT_DIR"/06 || exit
    TEMP_VAR="$(gcc -I"$FRALLFILES_DIR" -o "$ROOT_DIR"/06/build/aoc62 aoc62.c "$ROOT_DIR"/build/frallfiles.o)"
    echo "$TEMP_VAR"
fi

# Running aoc6
if [[ "$RUN_ALL" == 1 ]] || [[ "$RUN_6" == 1 ]]; then
    echo ""
    echo "aoc61 is baked in aoc62"
    echo "Running aoc62"
    TEMP_VAR="$("$ROOT_DIR"/06/build/aoc62)"
    echo "$TEMP_VAR"
fi

# Building aoc7
if [[ "$BUILD_ALL" == 1 ]] || [[ "$BUILD_7" == 1 ]]; then
    cd "$ROOT_DIR"/07 || exit
    echo ""
    echo "Building aoc71"
    mkdir -p "$ROOT_DIR"/07/build
    TEMP_VAR="$(gcc -I"$FRALLFILES_DIR" -o "$ROOT_DIR"/07/build/aoc71 aoc71.c "$ROOT_DIR"/build/frallfiles.o "$ROOT_DIR"/build/frallfiles_matrixprint.o)"
    echo "$TEMP_VAR"
    echo "Building aoc72"
    TEMP_VAR="$(gcc -I"$FRALLFILES_DIR" -o "$ROOT_DIR"/07/build/aoc71 aoc72.c "$ROOT_DIR"/build/frallfiles.o "$ROOT_DIR"/build/frallfiles_matrixprint.o)"
    echo "$TEMP_VAR"
fi

# Running aoc7
if [[ "$RUN_ALL" == 1 ]] || [[ "$RUN_7" == 1 ]]; then
    echo ""
    echo "Running aoc71"
    TEMP_VAR="$("$ROOT_DIR"/07/build/aoc71)"
    echo "$TEMP_VAR"
    echo "Running aoc72"
    TEMP_VAR="$("$ROOT_DIR"/07/build/aoc72)"
    echo "$TEMP_VAR"
fi

# Building aoc8
if [[ "$BUILD_ALL" == 1 ]] || [[ "$BUILD_8" == 1 ]]; then
    cd "$ROOT_DIR"/08 || exit
    echo ""
    echo "Building aoc81"
    mkdir -p "$ROOT_DIR"/08/build
    # TEMP_VAR="$(gcc -o "$ROOT_DIR"/08/build/aoc81 aoc81.c -lm)"
    TEMP_VAR="$(gcc -I"$FRALLFILES_DIR" -o "$ROOT_DIR"/08/build/aoc81 aoc81.c -lm "$ROOT_DIR"/build/frallfiles.o)"
    echo "$TEMP_VAR"
    echo "Building aoc82"
    # TEMP_VAR="$(gcc -o "$ROOT_DIR"/08/build/aoc82 aoc82.c -lm)"
    TEMP_VAR="$(gcc -I"$FRALLFILES_DIR" -o "$ROOT_DIR"/08/build/aoc82 aoc82.c -lm "$ROOT_DIR"/build/frallfiles.o)"
    echo "$TEMP_VAR"
fi

# Running aoc8
if [[ "$RUN_ALL" == 1 ]] || [[ "$RUN_8" == 1 ]]; then
    echo ""
    echo "Running aoc81"
    TEMP_VAR="$("$ROOT_DIR"/08/build/aoc81)"
    echo "$TEMP_VAR"
    echo "Running aoc82"
    TEMP_VAR="$("$ROOT_DIR"/08/build/aoc82)"
    echo "$TEMP_VAR"
fi

# Building aoc9
if [[ "$BUILD_ALL" == 1 ]] || [[ "$BUILD_9" == 1 ]]; then
    cd "$ROOT_DIR"/09 || exit
    echo ""
    echo "Building aoc91"
    mkdir -p "$ROOT_DIR"/09/build
    TEMP_VAR="$(gcc -I"$FRALLFILES_DIR" -o "$ROOT_DIR"/09/build/aoc91 aoc91.c -lm "$ROOT_DIR"/build/frallfiles.o)"
    echo "$TEMP_VAR"
    echo "Building aoc92"
    TEMP_VAR="$(gcc -I"$FRALLFILES_DIR" -o "$ROOT_DIR"/09/build/aoc92 aoc92.c -lm "$ROOT_DIR"/build/frallfiles.o "$ROOT_DIR"/build/frallfiles_matrixprint.o)"
    echo "$TEMP_VAR"
fi

# Running aoc9
if [[ "$RUN_ALL" == 1 ]] || [[ "$RUN_9" == 1 ]]; then
    echo ""
    echo "aoc91 is inside aoc92"
    # TEMP_VAR="$("$ROOT_DIR"/09/build/aoc91)"
    # echo "$TEMP_VAR"
    echo "Running aoc92"
    TEMP_VAR="$("$ROOT_DIR"/09/build/aoc92)"
    echo "$TEMP_VAR"
fi
