#!/bin/sh
# Compila para ./moneta.
set -e
cd "$(dirname "$0")"
cobc -x -free -std=default -O2 -fnot-reserved=RECEIVED,NAME,CAPACITY \
    -fstatic-call -I src -o moneta \
    src/moneta.cob src/config.cob src/json.cob src/iris.cob src/events.cob \
    src/commands.cob src/update.cob src/system.c
