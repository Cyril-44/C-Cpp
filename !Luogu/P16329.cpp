#include <bits/stdc++.h>
constexpr int N = 505;
#ifdef CLANGD
#define N 5
#endif
template<typename T>constexpr inline T modInv(T x,T y){assert(x!=0);T u=0,v=1,a=x,m=y,t;while(a!=0){t=m/a;std::swap(a,m-=t*a);std::swap(u-=t*v,v);}assert(m==1);return u;}template<class Mod,typename Mod::value_type Default=0>requires std::integral<typename Mod::value_type>class MB{using Int=Mod::value_type;Int v;template<typename T>constexpr Int nrm(T x){if constexpr(std::is_unsigned_v<T>)return x<T(mod())?x:x%T(mod());else{Int res=-mod()<x&&x<mod()?x:x%mod();return(res<0?res+mod():res);}}public:static constexpr Int mod(){return Mod::value;}constexpr MB():v(Default){}template<typename T>constexpr MB(const T&r){v=nrm(r);}template<typename T>explicit constexpr operator T()const{return static_cast<T>(v);}constexpr Int operator()()const{return v;}constexpr MB&operator+=(const MB&r){if((v+=r.v)>=mod())v-=mod();return*this;}constexpr MB&operator-=(const MB&r){if((v-=r.v)<0)v+=mod();return*this;}constexpr MB&operator*=(const MB&r){if constexpr(std::is_same_v<Int,int>)v=nrm((uint64_t)v*r.v);else if constexpr(std::is_same_v<Int,int64_t>)v=nrm((unsigned __int128)v*r.v);else v=nrm(v*r.v);return*this;}constexpr MB&operator/=(const MB&r){return*this*=MB(modInv(r.v,mod()));}template<std::integral T>constexpr MB&operator^=(T n){if(n<0)assert(v!=0),v=1/v,n=-n;MB tmp=*this;for(*this=1;n;n>>=1){if(n&1)*this*=tmp;tmp*=tmp;}return*this;}constexpr MB operator-()const{return MB(-v);}constexpr MB&operator++(){return*this+=1;}constexpr MB&operator--(){return*this-=1;}constexpr MB operator++(int){MB tmp=*this;++*this;return tmp;}constexpr MB operator--(int){MB tmp=*this;--*this;return tmp;}constexpr bool operator!()const{return!v;}constexpr friend MB operator+(MB l,const MB&r){return l+=r;}constexpr friend MB operator-(MB l,const MB&r){return l-=r;}constexpr friend MB operator*(MB l,const MB&r){return l*=r;}constexpr friend MB operator/(MB l,const MB&r){return l/=r;}constexpr friend bool operator==(MB l,const MB&r){return l.v==r.v;}constexpr friend bool operator!=(MB l,const MB&r){return l.v!=r.v;}template<std::integral T>constexpr friend MB operator^(MB l,const T r){return l^=r;}template<typename IS>friend IS&operator>>(IS&is,MB&l){is>>l.v;l.v=l.nrm(l.v);return is;}template<typename OS>friend OS&operator<<(OS&os,const MB&r){return os<<r.v;}};
constexpr auto MOD = 998244353;
using Mint = MB<std::integral_constant<std::decay_t<decltype(MOD)>, MOD>>;
// struct Dynamic_ModInt { using value_type = int; static value_type value; };
// Dynamic_ModInt::value_type Dynamic_ModInt::value = 998244353, &Mod = Dynamic_ModInt::value;
// using Mint = MB<Dynamic_ModInt>;
struct Fact{Fact(const int n):aa(n+1,Mint(1)),ia(n+1),sz(n){aa[0]=1;for(int i=1;i<=n;i++)aa[i]=aa[i-1]*i;ia[n]=Mint(1)/aa[n];for(int i=n;i>=1;i--)ia[i-1]=ia[i]*i;}Mint C(int n,int m)const{if(n<0||m<0||n<m)[[unlikely]]return 0;if(n>sz)[[unlikely]]throw std::out_of_range("Expected n < "+std::to_string(sz)+", but found n = "+std::to_string(n)+".");return aa[n]*ia[m]*ia[n-m];}Mint A(int n,int m)const{if(n<0||m<0||n<m)[[unlikely]]return 0;if(n>sz)[[unlikely]]throw std::out_of_range("Expected n < "+std::to_string(sz)+", but found n = "+std::to_string(n)+".");return aa[n]*ia[n-m];}Mint F(int n)const{if(n<0)[[unlikely]]return 0;if(n>sz)[[unlikely]]throw std::out_of_range("Expected n < "+std::to_string(sz)+", but found n = "+std::to_string(n)+".");return aa[n];}private:std::vector<Mint>aa,ia;const int sz;};
// Fact F(5000000);
Mint f[N][N], g[N][N], sf[N][N], sg[N][N], _tf[N*3][N*3], _tg[N*3][N*3];
#define tf(i, j) _tf[i+N][j+N]
#define tg(i, j) _tg[i+N][j+N]
int a[N], p[N], lmt[N];
#define For(i, s, t) for (int i = (s); i <= (t); i++)
#define roF(i, s, t) for (int i = (s); i >= (t); i--)
int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    For(i, 1, n) scanf("%d", &a[i]);
    For(i, 1, n) scanf("%d", &p[i]);
    f[0][0] = sf[0][0] = 1;
    g[0][0] = sg[n+1][0] = 1;
    roF(i, n, 1) lmt[i] = lmt[i+1] + std::max(a[i], 1);
    For(i, 1, n) lmt[i] = m - lmt[i+1];
    for (int i = 1; i <= n; i++) fprintf(stderr, "%d%c", lmt[i], " \n"[i==n]);
    For(i, 1, n) {
        if (a[i]) {
            memset(_tf, 0, sizeof _tf);
            For(j, 0, lmt[i-1]) For(k, 0, lmt[i-1]) {
                tf(j + a[i], k + a[i]) += f[j][k];
                tf(j + a[i], k - a[i]) += f[j][k];
            }
            For(j, 0, lmt[i]) {
                For(k, 0, lmt[i]) f[j][k] = tf(j, k);
                For(k, -a[i], -1) f[j][0] += tf(j, k) * p[i];
            }
        } else {
            memset(_tf, 0, sizeof _tf);
            memset(_tg, 0, sizeof _tg);
            For(j, 0, lmt[i-1])
                For(k, 0, lmt[i-1]) {
                    tf(j+1, k+1) += f[j][k];
                    tf(j+m+1, k+m+1) -= f[j][k];
                    tg(j+1, k-1) += f[j][k];
                    tg(j+m+1, k-m-1) -= f[j][k];
                }
            For(j, 0, lmt[i]) For(k, 0, lmt[i]) tf(j, k) += tf(j-1, k-1);
            For(j, 0, lmt[i]) For(k, -m, lmt[i-1]) tg(j, k) += tg(j-1, k+1);
            For(j, 0, lmt[i]) {
                For(k, 0, lmt[i]) f[j][k] = tf(j, k) + tg(j, k);
                For(k, -m, -1) f[j][0] += tg(j, k) * p[i];
            }
        }
        For(j, 0, lmt[i]) sf[i][j] = f[j][0];
    }
    For(i, 1, n) lmt[i] = lmt[i-1] + std::max(a[i], 1);
    roF(i, n, 1) lmt[i] = m - lmt[i-1];
    roF(i, n, 1) {
        if (a[i]) {
            memset(_tf, 0, sizeof _tf);
            For(j, 0, lmt[i+1]) For(k, 0, lmt[i+1]) {
                tf(j + a[i], k + a[i]) += g[j][k];
                tf(j + a[i], k - a[i]) += g[j][k];
            }
            For(j, 0, lmt[i]) {
                For(k, 0, lmt[i]) g[j][k] = tf(j, k);
                For(k, -a[i], -1) sg[i][j] += tf(j, k) * p[i];
            }
        } else {
            memset(_tf, 0, sizeof _tf);
            memset(_tg, 0, sizeof _tg);
            For(j, 0, lmt[i+1]) For(k, 0, lmt[i+1]) {
                tf(j+1, k+1) += g[j][k];
                tf(j+m+1, k+m+1) -= g[j][k];
                tg(j+1, k-1) += g[j][k];
                tg(j+m+1, k-m-1) -= g[j][k];
            }
            For(j, 0, lmt[i]) For(k, 0, lmt[i]) tf(j, k) += tf(j-1, k-1);
            For(j, 0, lmt[i]) For(k, -m, lmt[i+1]) tg(j, k) += tg(j-1, k+1);
            For(j, 0, lmt[i]) {
                For(k, 0, lmt[i]) g[j][k] = tf(j, k) + tg(j, k);
                For(k, -m, -1) sg[i][j] += tg(j, k) * p[i];
            }
        }
        For(j, 0, lmt[i]) g[j][0] += sg[i][j];
    }
    Mint ans = 0;
    For(i, 0, n) For(j, 0, m) ans += sf[i][j] * sg[i+1][m-j];
    printf("%d\n", ans);
}