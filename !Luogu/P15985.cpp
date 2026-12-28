#include <bits/stdc++.h>
template<typename T>constexpr inline T modInv(T x,T y){assert(x!=0);T u=0,v=1,a=x,m=y,t;while(a!=0){t=m/a;std::swap(a,m-=t*a);std::swap(u-=t*v,v);}assert(m==1);return u;}template<class Mod,typename Mod::value_type Default=0>requires std::integral<typename Mod::value_type>class MB{using Int=Mod::value_type;Int v;template<typename T>constexpr Int nrm(T x){if constexpr(std::is_unsigned_v<T>)return x<T(mod())?x:x%T(mod());else{Int res=-mod()<x&&x<mod()?x:x%mod();return(res<0?res+mod():res);}}public:static constexpr Int mod(){return Mod::value;}constexpr MB():v(Default){}template<typename T>constexpr MB(const T&r){v=nrm(r);}template<typename T>explicit constexpr operator T()const{return static_cast<T>(v);}constexpr Int operator()()const{return v;}constexpr MB&operator+=(const MB&r){if((v+=r.v)>=mod())v-=mod();return*this;}constexpr MB&operator-=(const MB&r){if((v-=r.v)<0)v+=mod();return*this;}constexpr MB&operator*=(const MB&r){if constexpr(std::is_same_v<Int,int>)v=nrm((uint64_t)v*r.v);else if constexpr(std::is_same_v<Int,int64_t>)v=nrm((unsigned __int128)v*r.v);else v=nrm(v*r.v);return*this;}constexpr MB&operator/=(const MB&r){return*this*=MB(modInv(r.v,mod()));}template<std::integral T>constexpr MB&operator^=(T n){if(n<0)assert(v!=0),v=1/v,n=-n;MB tmp=*this;for(*this=1;n;n>>=1){if(n&1)*this*=tmp;tmp*=tmp;}return*this;}constexpr MB operator-()const{return MB(-v);}constexpr MB&operator++(){return*this+=1;}constexpr MB&operator--(){return*this-=1;}constexpr MB operator++(int){MB tmp=*this;++*this;return tmp;}constexpr MB operator--(int){MB tmp=*this;--*this;return tmp;}constexpr bool operator!()const{return!v;}constexpr friend MB operator+(MB l,const MB&r){return l+=r;}constexpr friend MB operator-(MB l,const MB&r){return l-=r;}constexpr friend MB operator*(MB l,const MB&r){return l*=r;}constexpr friend MB operator/(MB l,const MB&r){return l/=r;}constexpr friend bool operator==(MB l,const MB&r){return l.v==r.v;}constexpr friend bool operator!=(MB l,const MB&r){return l.v!=r.v;}template<std::integral T>constexpr friend MB operator^(MB l,const T r){return l^=r;}template<typename IS>friend IS&operator>>(IS&is,MB&l){is>>l.v;l.v=l.nrm(l.v);return is;}template<typename OS>friend OS&operator<<(OS&os,const MB&r){return os<<r.v;}};
constexpr auto MOD = (int)1e9 + 7;
using Mint = MB<std::integral_constant<std::decay_t<decltype(MOD)>, MOD>>;

constexpr int N = 1000005;
#ifdef CLANGD
# define N 15
#endif
Mint f[N], g[N], p[N];
// f[i]：单个玩家得分序列经过 i 的概率；
// g[i]：单个玩家在前 i-1 分就已经获得了胜利的概率；
// p[i]：单个玩家到了第 i 分之后一步成功的概率
int main() {
    int n, k, m;
    scanf("%d%d%d", &n, &k, &m);
    const Mint invk = Mint(1) / k;
    Mint sum = 1;
    f[0] = 1;
    for (int i = 1; i <= m; i++) {
        f[i] = sum * invk;
        sum += f[i];
        if (i >= k) sum -= f[i - k];
    }
    for (int i = std::max(0, m-k); i < m; i++) p[i] = Mint(i - (m-k) + 1) / k;
    
    for (int i = 1; i <= m; i++) g[i] = g[i-1] + f[i-1] * p[i-1];
    Mint ans;
    for (int i = 0; i < m; i++) {
        if (i < m-k) ans += f[i] * n;
        else ans += ((1 - g[i] ^ n) - (1 - g[i] - f[i] * p[i] ^ n)) / p[i]; 
    }
    printf("%d\n", ans());
}