import sys

adj = {}

with open(sys.argv[1]) as f:
    for line in f:
        left, right = line.strip().split("-")

        for lv in left.split(","):
            for rv in right.split(","):
                lv = int(lv)
                rv = int(rv)
                adj.setdefault(lv, set()).add(rv)
                adj.setdefault(rv, set()).add(lv)

for k, vs in sorted(adj.items()):
    print(k, *vs)

