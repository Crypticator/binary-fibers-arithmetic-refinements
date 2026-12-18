
from bisect import bisect_left
from collections import Counter
from decimal import Decimal, localcontext, ROUND_CEILING, ROUND_FLOOR
from fractions import Fraction
from math import isqrt

def prime(y):
    if not 2 <= y < 2**64:
        return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71):
        if y % p == 0:
            return y == p
    d, s = y-1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    # Deterministic Miller–Rabin bases for unsigned 64-bit integers.
    for a in (2,325,9375,28178,450775,9780504,1795265022):
        if a % y == 0:
            continue
        z = pow(a, d, y)
        if z in (1, y-1):
            continue
        for _ in range(s-1):
            z = (z*z) % y
            if z == y-1:
                break
        else:
            return False
    return True

def binary(k):
    N = 0
    parities = [0, 0]
    rare = [0, 0, 0]
    counts = Counter()
    for n in range(1<<(k-1), 1<<k, 2):
        y = n*n+1
        if not (prime(y) and prime(y+2)):
            continue
        N += 1
        w = n.bit_count()
        parities[w % 2] += 1
        pair = ((n+2).bit_count()-w, (n+4).bit_count()-w)
        a, b = pair
        assert (a == 1) if not (n & 2) else (a == b-1)
        counts[pair] += 1
        if n % 128 == 126:
            rare[(n>>7).bit_count() % 3] += 1
    # For b=1-t each pair (1,b) or (b-1,b) has probability 2^(-t-2).
    # Up to t=k+2 includes the observed support; add the exact tail.
    support = {(a, 1-t): Fraction(1, 2**(t+2))
               for t in range(k+3) for a in (1, -t)}
    assert counts.keys() <= support.keys()
    tv = (sum(abs(Fraction(counts[p], N)-v) for p,v in support.items())
          + (1-sum(support.values()))) / 2
    return N, parities, f"{float(tv)*100:.2f}%", rare

def eratos(N):
    s = bytearray(b'\1')*(N+1)
    s[:2] = b'\0\0'
    for p in range(2, isqrt(N)+1):
        if s[p]:
            s[p*p::p] = bytes((N-p*p)//p+1)
    return [p for p in range(3,N+1,2) if s[p]]

def sumset(xs, cap):
    return {u+v for i,u in enumerate(xs) for v in xs[i+1:] if u+v <= cap}

def band(x, C, precision):
    with localcontext() as ctx:
        ctx.prec = precision
        w = C * Decimal(x).ln()**2
        return (int(w.to_integral_value(rounding=ROUND_CEILING)),
                int((2*w).to_integral_value(rounding=ROUND_FLOOR)))

def exchanges(C):
    ps = eratos(20_000)
    start = bisect_left(ps, 10_000)
    total, none, unbalanced = 0, 0, 0
    all_bad = []
    for i in range(start, start+300):
        x = ps[i]
        l,h = band(x,C,60)
        assert (l,h)==band(x,C,90)
        left = sumset([x-p for p in ps[bisect_left(ps,x-h):i+1]], h)
        right = sumset([p-x for p in ps[i+1:bisect_left(ps,x+h+1)]], h)
        for d in range(l+(l%2),h+1,2):
            total += 1
            costs = sorted(t for t in left if d-t in right)
            none += not costs
            if not any(d <= 3*t <= 2*d for t in costs):
                unbalanced += 1
                all_bad.append((x,d,costs))
    return total, none, unbalanced, all_bad

if __name__ == '__main__':
    for k, n, percent in ((18,671,'4.63%'),(20,2101,'1.76%'),(22,6883,'1.78%')):
        observed = binary(k)
        assert observed[0] == n and observed[2] == percent
        if k == 22:
            assert observed[3] == [34,38,41]
        print('BITS', k, observed)
    for C, target in (('1.5',(19639,0,4)),('3',(39272,0,0))):
        observed = exchanges(Decimal(C))
        assert observed[:3] == target
        if C == '1.5':
            assert observed[3][0] == (10009,134,[2,36,44])
        print('EXCHANGES', C, observed)

