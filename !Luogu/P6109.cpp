#include <bits/stdc++.h>
template<typename bb>concept IntegerWithI128=std::integral<bb>||std::same_as<bb,__int128_t>||std::same_as<bb,__uint128_t>;class FastInputStream{static constexpr size_t db=1<<20;char eb[db];char*fb=nullptr,*gb=nullptr;FILE*hb;public:FastInputStream(FILE*ib=stdin):hb(ib){}[[gnu::always_inline]]char get(){if(fb==gb){fb=eb;gb=eb+fread(eb,1,db,hb);if(fb==gb)return EOF;}return*fb++;}FastInputStream&operator>>(bool&kb){int lb=get();while(~lb&&lb!='0'&&lb!='1')lb=get();kb=(lb=='1');return*this;}FastInputStream&operator>>(char&mb){mb=get();while(mb==' '||mb=='\r'||mb=='\n'||mb=='\t')mb=get();return*this;}template<IntegerWithI128 nb>FastInputStream&operator>>(nb&ob){int pb=get();bool qb=false;while(~pb&&(pb<'0'||pb>'9')&&pb!='-')pb=get();if constexpr(std::is_signed_v<nb>||std::same_as<nb,__int128_t>){if(pb=='-'){qb=true;pb=get();}}ob=0;while(pb>='0'&&pb<='9'){ob=(ob<<3)+(ob<<1)+(pb^'0');pb=get();}if(qb)ob=-ob;return*this;}template<std::floating_point rb>FastInputStream&operator>>(rb&sb){int tb=get();bool ub=false;while(~tb&&(tb<'0'||tb>'9')&&tb!='-')tb=get();if(tb=='-'){ub=true;tb=get();}__uint128_t vb=0;while(tb>='0'&&tb<='9'){vb=(vb<<3)+(vb<<1)+(tb^'0');tb=get();}sb=static_cast<rb>(vb);if(tb=='.'){rb wb=1.0;for(tb=get();tb>='0'&&tb<='9';tb=get()){sb+=(tb^'0')*(wb/=10.0);}}if(ub)sb=-sb;return*this;}FastInputStream&operator>>(char*xb){int yb=get();while(~yb&&(yb<=' '))yb=get();while(~yb&&(yb>' '))*xb++=yb,yb=get();*xb='\0';return*this;}}fin;class FastOutputStream{static constexpr size_t Bb=1<<20;char Cb[Bb],*Db=Cb;FILE*Eb;long double Fb=5e-6;unsigned char Gb=6;public:FastOutputStream(FILE*Hb=stdout):Eb(Hb){setvbuf(Eb,nullptr,_IONBF,0);}~FastOutputStream(){flush();}void flush(){fwrite(Cb,1,Db-Cb,Eb);Db=Cb;}[[gnu::always_inline]]void put(char Kb){if(Db==Cb+Bb)flush();*Db++=Kb;}unsigned char precision()const{return Gb;}FastOutputStream&precision(int Mb){Gb=Mb;Fb=0.5;while(Mb--)Fb*=0.1;return*this;}FastOutputStream&operator<<(char Nb){put(Nb);return*this;}FastOutputStream&operator<<(const char*Ob){while(*Ob)put(*Ob++);return*this;}FastOutputStream&operator<<(const std::string&Pb){for(char c:Pb)put(c);return*this;}template<IntegerWithI128 Qb>FastOutputStream&operator<<(Qb Rb){if(Rb==0){put('0');return*this;}Qb Sb=Rb;if constexpr(std::is_signed_v<Qb>||std::same_as<Qb,__int128_t>){if(Sb<0){put('-');Sb=-Sb;}}static char Tb[64];int Ub=0;while(Sb){Tb[Ub++]=static_cast<char>(Sb%10)^'0';Sb/=10;}while(Ub)put(Tb[--Ub]);return*this;}template<std::floating_point Vb>FastOutputStream&operator<<(Vb Wb){Wb+=Fb;if(Wb<0){put('-');Wb=-Wb;}__uint128_t Xb=static_cast<__uint128_t>(Wb);*this<<Xb;Vb Yb=Wb-static_cast<Vb>(Xb);if(Gb>0){put('.');for(unsigned Zb=Gb;Zb;--Zb){Yb*=10;int _b=static_cast<int>(Yb);put(_b^'0');Yb-=_b;}}return*this;}}fout;

constexpr int N = 50005, M = 500005;
constexpr int64_t INF = 1ll << 60;
#ifdef CLANGD
#define N 5
#define M 55
#endif
std::vector<std::tuple<int,int,int>> lmod[N], rmod[N];
std::vector<std::tuple<int,int,int,int>> lqry[20], rqry[20];
int64_t ans[M];
int n;
#define mid ((l+r)>>1)
struct Insert {
    int L, R, xl, xr, id;
    void work(int u=1, int l=1, int r=n, int d=0) {
        if (L <= l) rqry[d].emplace_back(R, xl, xr, id);
        else if (R >= r) lqry[d].emplace_back(L, xl, xr, id);
        else {
            if (L <= mid) work(u<<1, l, mid, d+1);
            if (mid < R) work(u<<1|1, mid+1, r, d+1);
        }
    }
    Insert(int i) : id(i) { fin >> L >> xl >> R >> xr; }
};
std::vector<int> lchk[20], rchk[20];
void getchk(int u=1, int l=1, int r=n, int d=0) {
    lchk[d].push_back(l), rchk[d].push_back(r);
    if (l != r) getchk(u<<1, l, mid, d+1), getchk(u<<1|1, mid+1, r, d+1);
}
class SegTr { // 支持重置最大值标记为当前值的历史max线段树
    struct Node {
        struct Mat { // Max+ 矩阵
            int64_t a00, a10; // [a00, -oo      ]
            bool a11;         // [a10, -oo * a11]
            friend Mat operator*(const Mat& x, const Mat& y) {
                return Mat{ x.a00 + y.a00,
                            std::max(x.a10 + y.a00, -INF * x.a11 + y.a10), x.a11 || y.a11 };
            }
            friend Mat operator+(const Mat& x, const Mat& y) {
                return Mat{std::max(x.a00, y.a00), std::max(x.a10, y.a10), false};
            }
        } tag, base;
        void pull(const Mat& t) { tag = t * tag, base = t * base; }
    } tr[N << 2];
    int L, R; Node::Mat X;
    void pushdown(int u) {
        tr[u<<1].pull(tr[u].tag);
        tr[u<<1|1].pull(tr[u].tag);
        tr[u].tag = {};
    }
    void pushup(int u) { tr[u].base = tr[u<<1].base + tr[u<<1|1].base; }
    void upd(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].pull(X);
        pushdown(u);
        if (L <= mid) upd(u<<1, l, mid);
        if (mid < R) upd(u<<1|1, mid+1, r);
        pushup(u);
    }
    int64_t inq(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].base.a10;
        pushdown(u);
        if (R <= mid) return inq(u<<1, l, mid);
        if (mid < L) return inq(u<<1|1, mid+1, r);
        return std::max(inq(u<<1, l, mid), inq(u<<1|1, mid+1, r));
    }
public:
    void clear() { memset(tr, 0, sizeof tr); }
    void update(int l, int r, int64_t v00, int64_t v10, bool v11) { L=l, R=r, X={v00,v10,v11}; upd(1, 1, n); }
    int64_t inquire(int l, int r) { L=l, R=r; return inq(1, 1, n); }
} f;
int main() {
    int m, q; fin >> n >> m >> q;
    for (int l1, l2, r1, r2, x; m--; ) {
        fin >> l1 >> l2 >> r1 >> r2 >> x;
        lmod[l1].emplace_back(l2, r2, x);
        rmod[r1].emplace_back(l2, r2, x);
    }
    for (int i = 1; i <= q; i++)
        Insert(i).work();
    getchk();
    for (int d = 0; !lchk[d].empty(); d++) {
        std::reverse(lchk[d].begin(), lchk[d].end());
        std::sort(lqry[d].rbegin(), lqry[d].rend());
        std::sort(rqry[d].begin(), rqry[d].end());
        
        f.update(1, n, 0, 0, true); // rqry
        auto it = rqry[d].begin();
        auto jt = rchk[d].begin();
        for (int i = 1; i <= n; i++) {
            for (const auto &[l, r, v] : lmod[i]) f.update(l, r, v, v, false);
            for (; it != rqry[d].end(); ++it) {
                auto [_i, l, r, id] = *it;
                if (_i != i) break;
                ans[id] = std::max(ans[id], f.inquire(l, r));
            }
            for (const auto &[l, r, v] : rmod[i]) f.update(l, r, -v, -v, false);
            if (jt != rchk[d].end() && *jt == i) f.update(1, n, 0, 0, true), ++jt;
        }
        
        f.update(1, n, 0, 0, true); // lqry
        it = lqry[d].begin();
        jt = lchk[d].begin();
        for (int i = n; i >= 1; i--) {
            for (const auto &[l, r, v] : rmod[i]) f.update(l, r, v, v, false);
            for (; it != lqry[d].end(); ++it) {
                auto [_i, l, r, id] = *it;
                if (_i != i) break;
                ans[id] = std::max(ans[id], f.inquire(l, r));
            }
            for (const auto &[l, r, v] : lmod[i]) f.update(l, r, -v, -v, false);
            if (jt != lchk[d].end() && *jt == i) f.update(1, n, 0, 0, true), ++jt;
        }
    }
    for (int i = 1; i <= q; i++)
        fout << ans[i] << '\n';
}
