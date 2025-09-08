#!/bin/sh

for wl in wl0 wl1; do
    devpath=$(wl -i ${wl} devpath)
    for line in $(wl -i ${wl} rpcalvars); do
        nvram set ${devpath}${line}
    done
done
nvram commit
