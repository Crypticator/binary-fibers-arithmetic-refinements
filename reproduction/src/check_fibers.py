import csv
from math import isqrt

def prime(n):
    return n == 2 or (n > 2 and n % 2 == 1 and all(n % d for d in range(3, isqrt(n)+1, 2)))

with open('fiber_witnesses.csv') as f:
    for row in csv.DictReader(f):
        k,b,c = (int(row[t]) for t in ('size','and_output','or_output'))
        mask = (1 << (k+2)) - 1
        assert b & mask == (1 << (k+1))
        assert (c+1) & mask == (1 << (k+1))
        A = [b+(1<<j)-1 for j in range(1,k+1)]
        O = [c-(1<<j) for j in range(1,k+1)]
        assert all((n & (n+1)) == b and prime(n) for n in A)
        assert all((n | (n+1)) == c and prime(n) for n in O)
        print(k, b, c)
assert all(prime(15 + s*(1<<j)) for s in (-1,1) for j in range(1,4))
