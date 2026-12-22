#include <bits/stdc++.h>
constexpr int N = 200005;
#ifdef CLANGD
# define N 25
#endif
template<typename T>constexpr inline T modInv(T x,T y){assert(x!=0);T u=0,v=1,a=x,m=y,t;while(a!=0){t=m/a;std::swap(a,m-=t*a);std::swap(u-=t*v,v);}assert(m==1);return u;}template<class Mod,typename Mod::value_type Default=0>requires std::integral<typename Mod::value_type>class MB{using Int=Mod::value_type;Int v;template<typename T>constexpr Int nrm(T x){if constexpr(std::is_unsigned_v<T>)return x<T(mod())?x:x%T(mod());else{Int res=-mod()<x&&x<mod()?x:x%mod();return(res<0?res+mod():res);}}public:static constexpr Int mod(){return Mod::value;}constexpr MB():v(Default){}template<typename T>constexpr MB(const T&r){v=nrm(r);}template<typename T>explicit constexpr operator T()const{return static_cast<T>(v);}constexpr Int operator()()const{return v;}constexpr MB&operator+=(const MB&r){if((v+=r.v)>=mod())v-=mod();return*this;}constexpr MB&operator-=(const MB&r){if((v-=r.v)<0)v+=mod();return*this;}constexpr MB&operator*=(const MB&r){if constexpr(std::is_same_v<Int,int>)v=nrm((uint64_t)v*r.v);else if constexpr(std::is_same_v<Int,int64_t>)v=nrm((unsigned __int128)v*r.v);else v=nrm(v*r.v);return*this;}constexpr MB&operator/=(const MB&r){return*this*=MB(modInv(r.v,mod()));}template<std::integral T>constexpr MB&operator^=(T n){if(n<0)assert(v!=0),v=1/v,n=-n;MB tmp=*this;for(*this=1;n;n>>=1){if(n&1)*this*=tmp;tmp*=tmp;}return*this;}constexpr MB operator-()const{return MB(-v);}constexpr MB&operator++(){return*this+=1;}constexpr MB&operator--(){return*this-=1;}constexpr MB operator++(int){MB tmp=*this;++*this;return tmp;}constexpr MB operator--(int){MB tmp=*this;--*this;return tmp;}constexpr bool operator!()const{return!v;}constexpr friend MB operator+(MB l,const MB&r){return l+=r;}constexpr friend MB operator-(MB l,const MB&r){return l-=r;}constexpr friend MB operator*(MB l,const MB&r){return l*=r;}constexpr friend MB operator/(MB l,const MB&r){return l/=r;}constexpr friend bool operator==(MB l,const MB&r){return l.v==r.v;}constexpr friend bool operator!=(MB l,const MB&r){return l.v!=r.v;}template<std::integral T>constexpr friend MB operator^(MB l,const T r){return l^=r;}template<typename IS>friend IS&operator>>(IS&is,MB&l){is>>l.v;l.v=l.nrm(l.v);return is;}template<typename OS>friend OS&operator<<(OS&os,const MB&r){return os<<r.v;}};
constexpr auto MOD = (int)1e9 + 7;
using Mint = MB<std::integral_constant<std::decay_t<decltype(MOD)>, MOD>>;
int n;
class SegTr {
    struct Node {
        int mn, cnt, mnadd;
        Mint sum, asum, prod = 1, add;
        void pull(int pre, int t, Mint p, Mint a) {
            mn += t, mnadd += t;
            if (pre == mn) {
                sum -= asum;
                asum = asum * p + a * cnt;
                sum += asum;
                prod *= p, add = add * p + a;
            }
        }
    } tr[N << 2];
    int L, R; int X1; Mint X2, X3;
    void pushup(int u) {
        if (tr[u<<1].mn < tr[u<<1|1].mn) tr[u].mn = tr[u<<1].mn, tr[u].cnt = tr[u<<1].cnt, tr[u].asum = tr[u<<1].asum;
        else if (tr[u<<1].mn > tr[u<<1|1].mn) tr[u].mn = tr[u<<1|1].mn, tr[u].cnt = tr[u<<1|1].cnt, tr[u].asum = tr[u<<1|1].asum;
        else tr[u].mn = tr[u<<1].mn, tr[u].cnt = tr[u<<1].cnt + tr[u<<1|1].cnt, tr[u].asum = tr[u<<1].asum + tr[u<<1|1].asum;
        tr[u].sum = tr[u<<1].sum + tr[u<<1|1].sum;
    }
    void pushdown(int u) {
        tr[u<<1].pull(tr[u].mn, tr[u].mnadd, tr[u].prod, tr[u].add);
        tr[u<<1|1].pull(tr[u].mn, tr[u].mnadd, tr[u].prod, tr[u].add);
        tr[u].mnadd = 0, tr[u].prod = 1, tr[u].add = 0;
    }
    void upd(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].pull(X1, X1, X2, X3);
        int mid = l + r >> 1;
        pushdown(u);
        if (L <= mid) upd(u<<1, l, mid);
        if (mid < R) upd(u<<1|1, mid+1, r);
        pushup(u);
    }
    Mint inq(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].sum;
        int mid = l + r >> 1;
        pushdown(u);
        Mint res = 0;
        if (L <= mid) res += inq(u<<1, l, mid);
        if (mid < R) res += inq(u<<1|1, mid+1, r);
        return res;
    }
public:
    void update(int l, int r, int x1, Mint x2, Mint x3) { L=l,R=r,X1=x1,X2=x2,X3=x3; upd(1, 1, n); }
    Mint inquire(int l, int r) { L=l,R=r; return inq(1, 1, n); }
    void build(int u=1, int l=1, int r=n) {
        if (l == r) {
            scanf("%d", &tr[u].sum);
            tr[u].asum = tr[u].sum;
            tr[u].cnt = 1;
        } else {
            int mid = l + r >> 1;
            build(u<<1, l, mid);
            build(u<<1|1, mid+1, r);
            pushup(u);
        }
    }
} f;
std::vector<std::pair<int,int>> unblocks[N];
int main() {
    int m;
    scanf("%d%d", &n, &m);
    f.build();
    for (int op, l, r, v, i = 1; i <= m; i++) {
        for (auto [l, r] : unblocks[i])
            f.update(l, r, -1, 1, 0);
        scanf("%d%d%d", &op, &l, &r);
        if (op <= 3) scanf("%d", &v);
        if (op == 1) f.update(l, r, 0, 1, v);
        else if (op == 2) f.update(l, r, 0, v, 0);
        else if (op == 3) {
            f.update(l, r, 1, 1, 0);
            unblocks[i + v + 1].emplace_back(l, r);
        }
        else printf("%d\n", f.inquire(l, r));
    }
}