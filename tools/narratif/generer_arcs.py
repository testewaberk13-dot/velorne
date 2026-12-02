#!/usr/bin/env python3
"""Écrit godot/data/narratif/{quetes,dialogues,evenements}/arc02.json … arc17.json depuis tools/narratif/arcs_*.py."""
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
import arcs_02_06, arcs_07_11, arcs_12_17

tot = [0, 0, 0]
for mod in (arcs_02_06, arcs_07_11, arcs_12_17):
    for fn in mod.ARCS:
        A = fn()
        q, d, e = A.write()
        tot[0] += q; tot[1] += d; tot[2] += e
        print("arc %02d %-40s quêtes %2d  dialogues %2d  événements %d" % (A.n, A.titre, q, d, e))
print("total", tot)
