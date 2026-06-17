#!/bin/sh
set -eu
meson setup builddir "$@"
meson test -C builddir
meson compile -C builddir
