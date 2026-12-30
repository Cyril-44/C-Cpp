#include <bits/stdc++.h>
template<typename T>constexpr inline T modInv(T x,T y){assert(x!=0);T u=0,v=1,a=x,m=y,t;while(a!=0){t=m/a;std::swap(a,m-=t*a);std::swap(u-=t*v,v);}assert(m==1);return u;}template<class Mod,typename Mod::value_type Default=0>requires std::integral<typename Mod::value_type>class MB{using Int=Mod::value_type;Int v;template<typename T>constexpr Int nrm(T x){if constexpr(std::is_unsigned_v<T>)return x<T(mod())?x:x%T(mod());else{Int res=-mod()<x&&x<mod()?x:x%mod();return(res<0?res+mod():res);}}public:static constexpr Int mod(){return Mod::value;}constexpr MB():v(Default){}template<typename T>constexpr MB(const T&r){v=nrm(r);}template<typename T>explicit constexpr operator T()const{return static_cast<T>(v);}constexpr Int operator()()const{return v;}constexpr MB&operator+=(const MB&r){if((v+=r.v)>=mod())v-=mod();return*this;}constexpr MB&operator-=(const MB&r){if((v-=r.v)<0)v+=mod();return*this;}constexpr MB&operator*=(const MB&r){if constexpr(std::is_same_v<Int,int>)v=nrm((uint64_t)v*r.v);else if constexpr(std::is_same_v<Int,int64_t>)v=nrm((unsigned __int128)v*r.v);else v=nrm(v*r.v);return*this;}constexpr MB&operator/=(const MB&r){return*this*=MB(modInv(r.v,mod()));}template<std::integral T>constexpr MB&operator^=(T n){if(n<0)assert(v!=0),v=1/v,n=-n;MB tmp=*this;for(*this=1;n;n>>=1){if(n&1)*this*=tmp;tmp*=tmp;}return*this;}constexpr MB operator-()const{return MB(-v);}constexpr MB&operator++(){return*this+=1;}constexpr MB&operator--(){return*this-=1;}constexpr MB operator++(int){MB tmp=*this;++*this;return tmp;}constexpr MB operator--(int){MB tmp=*this;--*this;return tmp;}constexpr bool operator!()const{return!v;}constexpr friend MB operator+(MB l,const MB&r){return l+=r;}constexpr friend MB operator-(MB l,const MB&r){return l-=r;}constexpr friend MB operator*(MB l,const MB&r){return l*=r;}constexpr friend MB operator/(MB l,const MB&r){return l/=r;}constexpr friend bool operator==(MB l,const MB&r){return l.v==r.v;}constexpr friend bool operator!=(MB l,const MB&r){return l.v!=r.v;}template<std::integral T>constexpr friend MB operator^(MB l,const T r){return l^=r;}template<typename IS>friend IS&operator>>(IS&is,MB&l){is>>l.v;l.v=l.nrm(l.v);return is;}template<typename OS>friend OS&operator<<(OS&os,const MB&r){return os<<r.v;}};
constexpr auto MOD = 998244353;
using Mint = MB<std::integral_constant<std::decay_t<decltype(MOD)>, MOD>>;
struct Fact{Fact(const int n):aa(n+1,Mint(1)),ia(n+1),sz(n){aa[0]=1;for(int i=1;i<=n;i++)aa[i]=aa[i-1]*i;ia[n]=Mint(1)/aa[n];for(int i=n;i>=1;i--)ia[i-1]=ia[i]*i;}Mint C(int n,int m)const{if(n<0||m<0||n<m)[[unlikely]]return 0;if(n>sz)[[unlikely]]throw std::out_of_range("Expected n < "+std::to_string(sz)+", but found n = "+std::to_string(n)+".");return aa[n]*ia[m]*ia[n-m];}Mint A(int n,int m)const{if(n<0||m<0||n<m)[[unlikely]]return 0;if(n>sz)[[unlikely]]throw std::out_of_range("Expected n < "+std::to_string(sz)+", but found n = "+std::to_string(n)+".");return aa[n]*ia[n-m];}Mint F(int n)const{if(n<0)[[unlikely]]return 0;if(n>sz)[[unlikely]]throw std::out_of_range("Expected n < "+std::to_string(sz)+", but found n = "+std::to_string(n)+".");return aa[n];}private:std::vector<Mint>aa,ia;const int sz;};
Fact F(10000000);

/* 将操作序列唯一化，构造双射：先令大的-小的=d
 *   U: d++
 *   D: d--，保证 d>1
 *   R: d=0
 * 注意到有 U 个数一定为 B
 * 接下来做结构的化简，考虑将 U + UD形成的括号序列 抽象为一个 P
 * 那原来的操作序列一定是 PR...RPPPP，最后那个 R 后面的 P 一定是 B-A 个
 * 考虑这种序列中 P R 的数量由什么决定：其实只由“辅助”的合法括号对数决定
 * 我们枚举这个合法括号对数 k，那：P: B-k 个，R: N-(B-K)-2K = N-B-k 个
 * 排除掉后面的 RPPPP ，前面的 P R 自由组合的系数就是 (N-B+A-2k-1, A-k)
 * 接下来考虑把合法括号序列插进去，有一种很巧妙的办法：
 * 把 U()U()U() 这样的，第一个 U 先拿掉，然后
    将括号序列拍到坐标系上，折线不能逾越 y=x 这条线，
    最终点应该是 (B-1, k)。每一个后缀 max(y-x) 增加的时刻，对应的就是一个分界线。
 * 这种 Catalan 计数，显然得到方案数是 (B-1 + k, k) - (B-1 + k, k - 1)
 * 这题大体就做完了。
 * 最后考虑整个序列没有 R 的情况，此时有前置条件 A+B=N.
 * 仍然把第一个 U 提出来，之后去做 Catalan 计数
    得到 (A + B-1, A) - (A + B-1, A-1)
 * 为了方便，令 f(x,y) 表示将 x 个左括号，塞到长 2y 的合法括号序列中的方案数
    则其一般式子为 (x+2y-1, y) - (x+2y-1, y-1)，即到 (y, x+y-1) 的方案数
 * 那么上述两个式子分别可以写作 f(B-k, k) 和 f(B-A, A)
 */
inline Mint f(int x, int y) {
    if (x == 0) return int(y == 0);
    if (y == 0) return 1;
    return F.C(y*2 + x-1, y) - F.C(y*2 + x-1, y - 1);
}
int main() {
    int N, A, B;
    scanf("%d%d%d", &N, &A, &B);
    Mint ans;
    for (int k = 0; k <= std::min({A, N-B}); k++)
        ans += f(B - k, k) * F.C(N-B+A-k*2-1, A-k);
    if (A+B == N) ans += f(B-A, A);
    printf("%d\n", ans());
}
