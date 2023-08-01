#!/usr/bin/env bash

rm -f gnufile.gplot
FILEIN=$1

cat > gnufile.gplot << EOF
set log y
set title "Power Spectral Density"
set terminal wxt
plot "${FILEIN}" u 1:2
EOF

gnuplot -persist gnufile.gplot

rm -f gnufile.gplot

