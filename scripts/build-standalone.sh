#!/bin/sh
set -eu

cd "$(dirname "$0")/.."
{
    head -n 2 src/main.cpp
    printf '%s\n' '// Standalone edition. Regenerate with sh scripts/build-standalone.sh.' \
        '#include <cmath>' '#include <cstdio>' '#include <fstream>' '#include <iomanip>' \
        '#include <iostream>' '#include <sstream>' '#include <string>' '#include <utility>' '' \
        'using namespace std;' ''

    # Keep the full edition in sync with the presenter files without duplicating edits.
    sed '/^#ifndef /d; /^#define /d; /^#include /d; /^#endif/d' src/PennyPilot.h
    for topic in main input records reports; do
        printf '\n// %s.cpp\n' "$topic"
        sed '1,/^using namespace std;$/d' "src/$topic.cpp"
    done
} > ClearLedger.cpp
