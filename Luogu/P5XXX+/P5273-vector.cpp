#define _USE_MATH_DEFINES
#include <bits/stdc++.h>
// P5273: formal power series exponentiation with dynamically sized buffers.

using namespace std;
using ll = long long;

#define DFT (true)
#define IDFT (false)
#define MOD (998244353ll)

template < typename T = int >
inline T read(void);

vector<int> pos;
ll g(3), inv_g;

ll qpow(ll a, ll b, ll mod = MOD){
    if(b < 0)return 0;
    ll ret(1), mul(a);
    while(b){
        if(b & 1)ret = ret * mul % mod;
        b >>= 1;
        mul = mul * mul % mod;
    }return ret;
}

class Polynomial{
public:
    int len;
    vector<ll> poly;
    Polynomial(void){
        len = 0;
        poly.clear();
    }
    void Reverse(void){
        if(pos.size() != static_cast<size_t>(len)) {
            pos.resize(len);
            pos[0] = 0;
            for(int i = 1; i < len; ++i)
                pos[i] = (pos[i >> 1] >> 1) | (i & 1 ? len >> 1 : 0);
        }
        for(int i = 0; i < len; ++i)if(i < pos[i])swap(poly[i], poly[pos[i]]);
    }
    void NTT(bool pat){
        Reverse();
        for(int siz = 2; siz <= len; siz <<= 1){
            ll gn = qpow(pat ? g : inv_g, (MOD - 1) / siz);
            for(int p = 0; p < len; p += siz){
                int mid = siz >> 1; ll g(1);
                for(int i = 0; i < mid; ++i, (g *= gn) %= MOD){
                    auto tmp = g * poly[p + i + mid] % MOD;
                    poly[p + i + mid] = (poly[p + i] - tmp + MOD) % MOD;
                    poly[p + i] = (poly[p + i] + tmp) % MOD;
                }
            }
        }
        if(!pat){
            ll inv_len = qpow(len, MOD - 2);
            for(int i = 0; i < len; ++i)(poly[i] *= inv_len) %= MOD;
        }
    }
    void Derivate(void){
        poly[0] = 0;
        for(int i = 1; i < len; ++i)poly[i - 1] = i * poly[i] % MOD;
        poly[len - 1] = 0;
        --len;
        poly.resize(len);
    }
    void Integrate(void){
        poly.push_back(0);
        for(int i = len - 1; i >= 0; --i)poly[i + 1] = poly[i] * qpow(i + 1, MOD - 2) % MOD;
        poly[0] = 0;
        ++len;
    }
    void Resize(int P){
        poly.resize(P, 0);
        len = P;
    }
    void Print(void){
        for(int i = 0; i < len; ++i)printf("%lld ", poly[i]);
        printf("\n");
    }
}basic[13];

Polynomial*& Inverse(Polynomial* baseF, int len){
    static Polynomial *H = basic, *G = basic + 1, *F = basic + 2;
    if(len == 1)return G->Resize(1), G->poly[0] = qpow(baseF->poly[0], MOD - 2), G;
    swap(H, Inverse(baseF, (len + 1) >> 1));
    int base(1); while(base < (len << 1))base <<= 1;
    H->Resize(base), G->Resize(base), F->Resize(base);
    fill(F->poly.begin(), F->poly.end(), 0);
    copy_n(baseF->poly.begin(), min(len, baseF->len), F->poly.begin());
    H->NTT(DFT), F->NTT(DFT);
    for(int i = 0; i < base; ++i)
        G->poly[i] = (2 * H->poly[i] % MOD - H->poly[i] * H->poly[i] % MOD * F->poly[i] % MOD + MOD) % MOD;
    G->NTT(IDFT), G->Resize(len);
    return G;
}

Polynomial*& Ln(Polynomial* baseF, int len){
    static Polynomial *G = basic + 6, *F = basic + 7;
    *F = *baseF;
    F->Resize(len);
    auto invF = Inverse(F, len);
    F->Derivate();
    int base(1); while(base < F->len + invF->len)base <<= 1;
    F->Resize(base), invF->Resize(base), G->Resize(base);
    F->NTT(DFT), invF->NTT(DFT);
    for(int i = 0; i < base; ++i)
        G->poly[i] = F->poly[i] * invF->poly[i] % MOD;
    G->NTT(IDFT), G->Resize(len - 1);
    G->Integrate();
    return G;
}

Polynomial*& Exp(Polynomial* baseF, int len){
    static Polynomial *H = basic + 8, *G = basic + 9, *F = basic + 10;
    if(len == 1)return G->Resize(1), G->poly[0] = 1, G;
    swap(H, Exp(baseF, (len + 1) >> 1));
    auto lnH = Ln(H, len);
    int base(1); while(base < (len << 1))base <<= 1;
    F->Resize(base), G->Resize(base), lnH->Resize(base), H->Resize(base);
    fill(F->poly.begin(), F->poly.end(), 0);
    copy_n(baseF->poly.begin(), len, F->poly.begin());
    F->NTT(DFT), H->NTT(DFT), lnH->NTT(DFT);
    for(int i = 0; i < base; ++i)
        G->poly[i] = (H->poly[i] * ((1 - lnH->poly[i] + MOD) % MOD) % MOD + F->poly[i] * H->poly[i] % MOD) % MOD;
    G->NTT(IDFT), G->Resize(len);
    return G;
}

Polynomial* Quickpow(Polynomial* baseF, int len, ll k1, ll k2, ll mx){
    static Polynomial *F = basic + 11, *H = basic + 12;
    *F = *baseF;
    int offset(0);
    while(offset < len && F->poly[offset] == 0)++offset;
    if(mx == 0 || offset == len || offset * mx >= len){
        F->poly.assign(len, 0);
        if(mx == 0)F->poly[0] = 1;
        return F;
    }
    ll mul = qpow(F->poly[offset], k2), inv = qpow(F->poly[offset], MOD - 2);
    for(int i = 0; i < len - offset; ++i)F->poly[i] = F->poly[i + offset];
    fill(F->poly.end() - offset, F->poly.end(), 0);
    for(int i = 0; i < len; ++i)(F->poly[i] *= inv) %= MOD;
    *H = *Ln(F, len);
    for(int i = 0; i < len; ++i)H->poly[i] = H->poly[i] * k1 % MOD;
    auto elnF = Exp(H, len);
    for(int i = len - 1; i >= offset * mx; --i)elnF->poly[i] = elnF->poly[i - offset * mx];
    for(int i = 0; i < min((ll)len, offset * mx); ++i)elnF->poly[i] = 0;
    for(auto i = 0; i < len; ++i)elnF->poly[i] = elnF->poly[i] * mul % MOD;
    return elnF;
}

Polynomial A;

tuple < ll, ll, ll > ReadIndex(void){
    ll ret1(0), ret2(0), mx(0);
    char c = getchar(); while(!isdigit(c))c = getchar();
    while(isdigit(c)){
        ((ret1 *= 10) += c - '0') %= MOD;
        ((ret2 *= 10) += c - '0') %= MOD - 1;
        mx = min<ll>(A.len, mx * 10 + c - '0');
        c = getchar();
    }return {ret1, ret2, mx};
}

int main(){
    inv_g = qpow(g, MOD - 2);
    A.len = read();
    if(A.len <= 0)return 0;
    ll k1, k2, mx;
    tie(k1, k2, mx) = ReadIndex();
    A.poly.resize(A.len);
    for(int i = 0; i < A.len; ++i)A.poly[i] = read();
    Quickpow(&A, A.len, k1, k2, mx)->Print();
    return 0;
}

template < typename T >
inline T read(void){
    T ret(0);
    int flag(1);
    char c = getchar();
    while(c != '-' && !isdigit(c))c = getchar();
    if(c == '-')flag = -1, c = getchar();
    while(isdigit(c)){
        ret *= 10;
        ret += int(c - '0');
        c = getchar();
    }
    ret *= flag;
    return ret;
}
