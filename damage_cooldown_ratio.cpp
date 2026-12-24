#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

template<typename T = int>
inline T read(void);

struct Fraction {
    ll a, b;
    Fraction(ll a = 0, ll b = 1) : a(a), b(b) {}
    
    Fraction Shrink(void) {
        ll div = __gcd(a, b);
        a /= div, b /= div;
        return *this;
    }
    
    friend const Fraction operator + (const Fraction &x, const Fraction &y) {
        ll below = x.b * y.b / __gcd(x.b, y.b);
        return Fraction(below / x.b * x.a + below / y.b * y.a, below).Shrink();
    }
    
    friend const Fraction operator / (const Fraction &x, const int &v) {
        return Fraction(x.a, x.b * v).Shrink();
    }
    
    friend const Fraction operator / (const Fraction &x, const Fraction &y) {
        return Fraction(x.a * y.b, x.b * y.a).Shrink();
    }
    
    friend const Fraction operator * (const Fraction &x, const Fraction &y) {
        return Fraction(x.a * y.a, x.b * y.b).Shrink();
    }
    
    friend const bool operator <= (const Fraction &x, const Fraction &y) {
        return x.a * y.b <= y.a * x.b;
    }
    
    friend const bool operator < (const Fraction &x, const Fraction &y) {
        return x.a * y.b < y.a * x.b;
    }
    
    friend const bool operator > (const Fraction &x, const Fraction &y) {
        return x.a * y.b > y.a * x.b;
    }
    
    void Desc(void) {
        this->Shrink();
        printf("%lld/%lld\n", this->a, this->b);
    }
};

int main() {
    int T = read();
    while(T--) {
        int K = read(), N = read();
        int A = read(), B = read(), C = read(), D = read();
        
        Fraction L{A, B}, R{C, D}; 
        L.Shrink(), R.Shrink();
        
        Fraction best_val{0, 1};
        
        // Case 1: X = L
        ll t1 = (ll)floor((double)K / ((double)L.a / L.b) / N);
        Fraction val1 = L * Fraction{t1 + 1, 1};
        if(val1 > best_val) best_val = val1;
        
        // Case 2: X = R  
        ll t2 = (ll)floor((double)K / ((double)R.a / R.b) / N);
        Fraction val2 = R * Fraction{t2 + 1, 1};
        if(val2 > best_val) best_val = val2;
        
        // Case 3: X = K/(t*N) for some integer t
        // We need to find all t such that L <= K/(t*N) <= R
        // This means: L <= K/(t*N) <= R
        // So: K/(R*N) <= t <= K/(L*N)
        
        ll min_t = (ll)ceil((double)K / ((double)R.a / R.b) / N);
        ll max_t = (ll)floor((double)K / ((double)L.a / L.b) / N);
        
        for(ll t = min_t; t <= max_t; t++) {
            if(t <= 0) continue;
            Fraction X{K, t * N};
            X.Shrink();
            
            if(L <= X && X <= R) {
                Fraction val = X * Fraction{t + 1, 1};
                if(val > best_val) best_val = val;
            }
        }
        
        best_val.Desc();
    }
    return 0;
}

template<typename T>
inline T read(void) {
    T ret(0);
    short flag(1);
    char c = getchar();
    while(c != '-' && !isdigit(c)) c = getchar();
    if(c == '-') flag = -1, c = getchar();
    while(isdigit(c)) {
        ret *= 10;
        ret += int(c - '0');
        c = getchar();
    }
    ret *= flag;
    return ret;
} 