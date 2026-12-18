#include <algorithm>
#include <array>
#include <cassert>
#include <cstdlib>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <vector>

constexpr int D = 57, O = 28;
using I = std::int64_t;
using Hist = std::array<I,D>;
using Residues = std::array<Hist,15>;
int wt(unsigned n) { return __builtin_popcount(n); }

Hist reference_by_blocks(int k, int h) {
    const int low = k/2, B = 1 << low, U = 1 << (k-low);
    const int h0 = h % B, h1 = h / B;
    std::array<Residues,2> lows{}, highs{};
    for (int b=1; b<B; b+=2) {
        int s = b+h0;
        ++lows[s/B][b%15][O+wt(s%B)-wt(b)];
    }
    for (int c=0;c<=1;++c) {
        for (int a=U/2; a+h1+c<U; ++a)
            ++highs[c][(a*B)%15][O+wt(a+h1+c)-wt(a)];
    }
    Hist result{};
    for (int c=0;c<=1;++c) for (int r=0;r<15;++r) for (int s=0;s<15;++s) {
        if (std::gcd(r+s,15)!=1 || std::gcd(r+s+h,15)!=1) continue;
        for(int u=-low;u<=low;++u) if (const I x=lows[c][r][O+u]; x)
            for(int v=-(k-low);v<=k-low;++v)
                result[O+u+v] += x*highs[c][s][O+v];
    }
    return result;
}

int main() {
    constexpr int Y = 1<<26;
    std::vector<bool> prime(Y,true);
    prime[0]=prime[1]=false;
    for (int p=2;p*p<Y;++p) if (prime[p])
        for (int x=p*p; x<Y; x+=p) prime[x]=false;
    std::ofstream csv("matched_gap_certificate.csv");
    csv << "bits,gap,prime_pairs,wheel_pairs,joint_tv_numerator\n";
    for (const int k : {10,21,24,26}) {
        const int hi=1<<k, lo=hi/2;
        std::map<int,Hist> counts;
        I pairs=0;
        int last=0;
        for (int p=lo;p<hi;++p) if (prime[p]) {
            if (last) {
                ++counts[p-last][O+wt(p)-wt(last)];
                ++pairs;
            }
            last=p;
        }
        long double sum=0;
        for (const auto &[h,A] : counts) {
            Hist Q=reference_by_blocks(k,h);
            if (k==10) {
                Hist direct{};
                for (int n=lo;n+h<hi;++n)
                    if (std::gcd(n,30)==1 && std::gcd(n+h,30)==1)
                        ++direct[O+wt(n+h)-wt(n)];
                assert(direct==Q);
            }
            I a=std::accumulate(A.begin(),A.end(),I(0));
            I q=std::accumulate(Q.begin(),Q.end(),I(0));
            assert(q>0);
            I num=0;
            for (int j=0;j<D;++j) num+=std::abs(A[j]*q-a*Q[j]);
            sum+=(long double)num/q;
            csv << k << ',' << h << ',' << a << ',' << q << ',' << num << '\n';
        }
        std::cout << k << " bits " << pairs << " pairs: " << std::fixed
                  << std::setprecision(7) << 50*sum/pairs << "%\n";
    }
}

