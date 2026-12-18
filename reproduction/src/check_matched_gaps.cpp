#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <vector>

constexpr int SHIFT = 28, D = 57;
using Hist = std::array<int64_t,D>;
using Layer = std::array<std::array<Hist,15>,2>;

Hist reference(int k, int h) {
    assert(h % 2 == 0 && k <= SHIFT);
    Layer from{}, to{};
    from[0][0][SHIFT] = 1;
    int power = 1;
    for (int i=0; i<k; ++i, power=(2*power)%15) {
        to = {};
        for (int c=0; c<2; ++c) for (int r=0; r<15; ++r)
            for (int j=SHIFT-i; j<=SHIFT+i; ++j) {
                if (!from[c][r][j]) continue;
                for (int x=0; x<2; ++x) {
                    int s=x+((h>>i)&1)+c, y=s&1;
                    if ((i==0 || i==k-1) && !(x && y)) continue;
                    to[s>>1][(r+x*power)%15][j+y-x] += from[c][r][j];
                }
            }
        from=to;
    }
    Hist out{};
    for (int r=0; r<15; ++r)
        if (std::gcd(r,15)==1 && std::gcd(r+h,15)==1)
            for (int j=0; j<D; ++j) out[j]+=from[0][r][j];
    return out;
}

int main() {
    constexpr int Y=1<<26;
    std::vector<bool> composite(Y/2);
    composite[0]=true;
    for (int p=3; p*p<Y; p+=2)
        if (!composite[p/2])
            for (int n=p*p; n<Y; n+=2*p) composite[n/2]=true;
    for (int k : {10,21,24,26}) {
        int lo=1<<(k-1), hi=1<<k, prev=-1;
        int64_t pairs=0;
        std::map<int,Hist> actual;
        for (int n=lo+1; n<hi; n+=2) if (!composite[n/2]) {
            if (prev>0) {
                ++pairs;
                ++actual[n-prev][SHIFT+__builtin_popcount(n)-__builtin_popcount(prev)];
            }
            prev=n;
        }
        long double discrepancy=0;
        for (const auto &[h,obs]:actual) {
            Hist ref=reference(k,h);
            if (k==10) {
                Hist direct{};
                for (int n=lo+1; n+h<hi; n+=2)
                    if (std::gcd(n,30)==1 && std::gcd(n+h,30)==1)
                        ++direct[SHIFT+__builtin_popcount(n+h)-__builtin_popcount(n)];
                assert(ref==direct);
            }
            int64_t obsN=std::accumulate(obs.begin(),obs.end(),int64_t(0));
            int64_t refN=std::accumulate(ref.begin(),ref.end(),int64_t(0));
            assert(refN>0);
            for (int j=0; j<D; ++j)
                discrepancy+=std::abs(obs[j]-(long double)obsN*ref[j]/refN);
        }
        std::cout << k << " bits " << pairs << " pairs: " << std::fixed << std::setprecision(7)
                  << 50*discrepancy/pairs << "%\n";
    }
}
