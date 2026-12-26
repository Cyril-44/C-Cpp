#include <bits/stdc++.h>
#include <cstdint>
constexpr int N=1;
constexpr int M[]{0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
template<typename T>constexpr inline T modInv(T x,T y){assert(x!=0);T u=0,v=1,a=x,m=y,t;while(a!=0){t=m/a;std::swap(a,m-=t*a);std::swap(u-=t*v,v);}assert(m==1);return u;}template<class Mod,typename Mod::value_type Default=0>requires std::integral<typename Mod::value_type>class MB{using Int=Mod::value_type;Int v;template<typename T>constexpr Int nrm(T x){if constexpr(std::is_unsigned_v<T>)return x<T(mod())?x:x%T(mod());else{Int res=-mod()<x&&x<mod()?x:x%mod();return(res<0?res+mod():res);}}public:static constexpr Int mod(){return Mod::value;}constexpr MB():v(Default){}template<typename T>constexpr MB(const T&r){v=nrm(r);}template<typename T>explicit constexpr operator T()const{return static_cast<T>(v);}constexpr Int operator()()const{return v;}constexpr MB&operator+=(const MB&r){if((v+=r.v)>=mod())v-=mod();return*this;}constexpr MB&operator-=(const MB&r){if((v-=r.v)<0)v+=mod();return*this;}constexpr MB&operator*=(const MB&r){if constexpr(std::is_same_v<Int,int>)v=nrm((uint64_t)v*r.v);else if constexpr(std::is_same_v<Int,int64_t>)v=nrm((unsigned __int128)v*r.v);else v=nrm(v*r.v);return*this;}constexpr MB&operator/=(const MB&r){return*this*=MB(modInv(r.v,mod()));}template<std::integral T>constexpr MB&operator^=(T n){if(n<0)assert(v!=0),v=1/v,n=-n;MB tmp=*this;for(*this=1;n;n>>=1){if(n&1)*this*=tmp;tmp*=tmp;}return*this;}constexpr MB operator-()const{return MB(-v);}constexpr MB&operator++(){return*this+=1;}constexpr MB&operator--(){return*this-=1;}constexpr MB operator++(int){MB tmp=*this;++*this;return tmp;}constexpr MB operator--(int){MB tmp=*this;--*this;return tmp;}constexpr bool operator!()const{return!v;}constexpr friend MB operator+(MB l,const MB&r){return l+=r;}constexpr friend MB operator-(MB l,const MB&r){return l-=r;}constexpr friend MB operator*(MB l,const MB&r){return l*=r;}constexpr friend MB operator/(MB l,const MB&r){return l/=r;}constexpr friend bool operator==(MB l,const MB&r){return l.v==r.v;}constexpr friend bool operator!=(MB l,const MB&r){return l.v!=r.v;}template<std::integral T>constexpr friend MB operator^(MB l,const T r){return l^=r;}template<typename IS>friend IS&operator>>(IS&is,MB&l){is>>l.v;l.v=l.nrm(l.v);return is;}template<typename OS>friend OS&operator<<(OS&os,const MB&r){return os<<r.v;}};
constexpr auto MOD = 998244353;
using Mint = MB<std::integral_constant<std::decay_t<decltype(MOD)>, MOD>>;

Mint hn[7], hr[7];
Mint early[2501], base[2801], add[2801];
inline bool isleap(int64_t y) { return (!(y%4) && y%100) || !(y%400); }
int main() {
    for (int m = 1, cnt = 0; m <= 12; m++)
        for (int d = 1; d <= M[m]; d++)
            hn[(m + d + 6 * (++cnt)) % 7] += m * d;
    for (int m = 1, cnt = 0; m <= 12; m++)
        for (int d = 1; d <= M[m] + (m==2); d++)
            hr[(m + d + 6 * (++cnt)) % 7] += m * d;
    for (int y = 2026, l = 0; y <= 2500; y++) {
        if (isleap(y))
            early[y] = y * hr[l], ++l %= 7;
        else
            early[y] = y * hn[l];
        early[y] += early[y-1];
    }
    for (int y = 1, l = 0; y <= 2800; y++) {
        if (!isleap(y)) base[y] = hn[l], add[y] = y * hn[l];
        else base[y] = hr[l], add[y] = y * hr[l], ++l %= 7;
        base[y] += base[y-1], add[y] += add[y-1];
    }

    std::cin.tie(nullptr)->sync_with_stdio(false);
    int T; int64_t n; std::cin >> T;
    while (T--) {
        std::cin >> n;
        if (n <= 2400) std::cout << early[n] << '\n';
        else {
            n -= 2400;
            int64_t cnt = n / 2800, last = 2400 + 2800 * cnt;
            int rem = n % 2800;
            std::cout << early[2400] + (Mint(2400 + last-2800) * cnt / 2) * base[2800] + cnt * add[2800] + last * base[rem] + add[rem] << '\n';
        }
    }
}