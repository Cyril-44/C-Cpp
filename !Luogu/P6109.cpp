#include <bits/stdc++.h>
template<typename bb>concept IntegerWithI128=std::integral<bb>||std::same_as<bb,__int128_t>||std::same_as<bb,__uint128_t>;class FastInputStream{static constexpr size_t db=1<<20;char eb[db];char*fb=nullptr,*gb=nullptr;FILE*hb;public:FastInputStream(FILE*ib=stdin):hb(ib){}[[gnu::always_inline]]char get(){if(fb==gb){fb=eb;gb=eb+fread(eb,1,db,hb);if(fb==gb)return EOF;}return*fb++;}FastInputStream&operator>>(bool&kb){int lb=get();while(~lb&&lb!='0'&&lb!='1')lb=get();kb=(lb=='1');return*this;}FastInputStream&operator>>(char&mb){mb=get();while(mb==' '||mb=='\r'||mb=='\n'||mb=='\t')mb=get();return*this;}template<IntegerWithI128 nb>FastInputStream&operator>>(nb&ob){int pb=get();bool qb=false;while(~pb&&(pb<'0'||pb>'9')&&pb!='-')pb=get();if constexpr(std::is_signed_v<nb>||std::same_as<nb,__int128_t>){if(pb=='-'){qb=true;pb=get();}}ob=0;while(pb>='0'&&pb<='9'){ob=(ob<<3)+(ob<<1)+(pb^'0');pb=get();}if(qb)ob=-ob;return*this;}template<std::floating_point rb>FastInputStream&operator>>(rb&sb){int tb=get();bool ub=false;while(~tb&&(tb<'0'||tb>'9')&&tb!='-')tb=get();if(tb=='-'){ub=true;tb=get();}__uint128_t vb=0;while(tb>='0'&&tb<='9'){vb=(vb<<3)+(vb<<1)+(tb^'0');tb=get();}sb=static_cast<rb>(vb);if(tb=='.'){rb wb=1.0;for(tb=get();tb>='0'&&tb<='9';tb=get()){sb+=(tb^'0')*(wb/=10.0);}}if(ub)sb=-sb;return*this;}FastInputStream&operator>>(char*xb){int yb=get();while(~yb&&(yb<=' '))yb=get();while(~yb&&(yb>' '))*xb++=yb,yb=get();*xb='\0';return*this;}}fin;class FastOutputStream{static constexpr size_t Bb=1<<20;char Cb[Bb],*Db=Cb;FILE*Eb;long double Fb=5e-6;unsigned char Gb=6;public:FastOutputStream(FILE*Hb=stdout):Eb(Hb){setvbuf(Eb,nullptr,_IONBF,0);}~FastOutputStream(){flush();}void flush(){fwrite(Cb,1,Db-Cb,Eb);Db=Cb;}[[gnu::always_inline]]void put(char Kb){if(Db==Cb+Bb)flush();*Db++=Kb;}unsigned char precision()const{return Gb;}FastOutputStream&precision(int Mb){Gb=Mb;Fb=0.5;while(Mb--)Fb*=0.1;return*this;}FastOutputStream&operator<<(char Nb){put(Nb);return*this;}FastOutputStream&operator<<(const char*Ob){while(*Ob)put(*Ob++);return*this;}FastOutputStream&operator<<(const std::string&Pb){for(char c:Pb)put(c);return*this;}template<IntegerWithI128 Qb>FastOutputStream&operator<<(Qb Rb){if(Rb==0){put('0');return*this;}Qb Sb=Rb;if constexpr(std::is_signed_v<Qb>||std::same_as<Qb,__int128_t>){if(Sb<0){put('-');Sb=-Sb;}}static char Tb[64];int Ub=0;while(Sb){Tb[Ub++]=static_cast<char>(Sb%10)^'0';Sb/=10;}while(Ub)put(Tb[--Ub]);return*this;}template<std::floating_point Vb>FastOutputStream&operator<<(Vb Wb){Wb+=Fb;if(Wb<0){put('-');Wb=-Wb;}__uint128_t Xb=static_cast<__uint128_t>(Wb);*this<<Xb;Vb Yb=Wb-static_cast<Vb>(Xb);if(Gb>0){put('.');for(unsigned Zb=Gb;Zb;--Zb){Yb*=10;int _b=static_cast<int>(Yb);put(_b^'0');Yb-=_b;}}return*this;}}fout;

constexpr int N = 50005, M = 500005;
#ifdef CLANGD
#define N 5
#define M 55
#endif
std::vector<std::tuple<int,int,int>> mods[N];
std::vector<std::tuple<int,int,int,int>> lqrys[N<<2], rqrys[N<<2];
int64_t ans[M];
int n;
struct Insert {
    int L, R, xl, xr, id;
    void work(int u=1, int l=1, int r=n) {
        int mid = l + r >> 1;
        if (l == r) lqrys[u].emplace_back(L, xl, xr, id);
        else if (R <= mid) work(u<<1, l, mid);
        else if (mid < L) work(u<<1|1, mid+1, r);
        else {
            lqrys[u].emplace_back(L, xl, xr, id);
            rqrys[u].emplace_back(R, xl, xr, id);
        }
    }
    Insert(int i) : id(i) { in(L), in(xl), in(R), in(xr); }
};
std::vector<std::tuple<int,int,int>> nodes[20];
void fetch(int u=1, int l=1, int r=n) {
    nodes[31 - __builtin_clz(u)].emplace_back(u, l, r);
    if (l == r) return;
    int mid = l + r >> 1;
    fetch(u<<1, l, mid), fetch(u<<1|1, mid+1, r);
}
struct SegTr {
    std::vector<int> backup;
    struct Node {
        struct Mat { // Max+ 矩阵
            int64_t a00, a10; // [a00, -oo      ]
            bool a11;         // [a10, -oo * a11]
            friend Mat operator*(Mat x, Mat y) {
                return Mat{ x.a00 + y.a00,
                            std::max(x.a10 + y.a00, )                };
            }
        };
        int64_t mx, add, hmx, hadd;
        bool st;
        void pull(int64_t ad, int64_t had = 0) {
            hadd = std::max(add += ad, had);
            hmx = std::max(mx += ad, hmx + had);
        }
        void pull2(int64_t ad) { hmx = mx += ad, add += ad; }
    } tr[N << 2], bak[N << 2];
    int L, R, X;
    void check(int u) {
        if (!tr[u].st) {
            backup.emplace_back(u);
            bak[u] = tr[u];
            tr[u].st = true;
        }
    }
    void pushdown(int u) {
        check(u<<1), check(u<<1|1);
        tr[u<<1].pull(tr[u].add, tr[u].hadd);
        tr[u<<1|1].pull(tr[u].add, tr[u].hadd);
        tr[u].add = tr[u].hadd = 0;
    }
    void pushdown2(int u) {
        tr[u<<1].pull2(tr[u].add);
        tr[u<<1|1].pull2(tr[u].add);
        tr[u].add = 0;
    }
    void pushup(int u) {
        tr[u].mx = std::max(tr[u<<1].mx, tr[u<<1|1].mx);
        tr[u].hmx = std::max(tr[u<<1].hmx, tr[u<<1|1].hmx);
    }
    void upd(int u, int l, int r) {
        check(u);
        if (L <= l && r <= R) return tr[u].pull(X);
        int mid = l + r >> 1;
        pushdown(u);
        if (L <= mid) upd(u<<1, l, mid);
        if (mid < R) upd(u<<1|1, mid+1, r);
        pushup(u);
    }
    void upd2(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].pull2(X);
        int mid = l + r >> 1;
        pushdown2(u);
        if (L <= mid) upd2(u<<1, l, mid);
        if (mid < R) upd2(u<<1|1, mid+1, r);
        pushup(u);
    }
    int64_t inq(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].hmx;
        int mid = l + r >> 1;
        check(u); pushdown(u);
        if (R <= mid) return inq(u<<1, l, mid);
        if (mid < L) return inq(u<<1|1, mid+1, r);
        return std::max(inq(u<<1, l, mid), inq(u<<1|1, mid+1, r));
    }
    void update(int l, int r, int x) { L=l, R=r, X=x; upd(1, 1, n); }
    void update2(int l, int r, int x) { L=l, R=r, X=x; upd2(1, 1, n); }
    int64_t inquire(int l, int r) { L=l, R=r; return inq(1, 1, n); }
    void restore() {
        for (int u : backup) tr[u] = bak[u];
        backup.clear();
    }
} f;
int main() {
    int m, q; fin >> n >> m >> q;
    for (int l1, l2, r1, r2, x; m--; ) {
        fin >> l1 >> l2 >> r1 >> r2 >> x;
        mods[l1].emplace_back(l2, r2, x);
        mods[r1+1].emplace_back(l2, r2, -x);
    }
    for (int i = 1; i <= q; i++)
        Insert(i).work();
    fetch();
    for (int dep = 0; !nodes[dep].empty(); dep++) {
        memset(f.tr, 0, sizeof f.tr);
        // fprintf(stderr, "===== Dep %d ====\n", dep);
        for (const auto &[u, l, r] : nodes[dep]) {
            // fprintf(stderr, "======== u=%d, [%d,%d] =======\n", u, l, r);
            int mid = l + r >> 1, idx = mid;
            for (int i = l; i <= mid; i++)
                for (const auto &[ml, mr, x] : mods[i]) {
                    f.update2(ml, mr, x);
                    // fprintf(stderr, "f2 [%d,%d] += %d\n", ml, mr, x);
                }

            // fprintf(stderr, "=== Lqry ===\n");
            std::sort(lqrys[u].rbegin(), lqrys[u].rend());
            for (const auto &[L, ql, qr, id] : lqrys[u]) {
                for (; idx > L; idx--)
                    for (const auto &[ml, mr, x] : mods[idx]) {
                        f.update(ml, mr, -x);
                        // fprintf(stderr, "idx=%d, f [%d,%d] += %d\n", idx, ml, mr, x);
                    }
                // fprintf(stderr, "ans[%d] <-- %lld\n", id, f.inquire(ql, qr));
                ans[id] = std::max(ans[id], f.inquire(ql, qr));
            }
            f.restore();

            // fprintf(stderr, "=== Rqry ===\n");
            std::sort(rqrys[u].begin(), rqrys[u].end());
            idx = mid+1;
            for (const auto &[R, ql, qr, id] : rqrys[u]) {
                for (; idx <= R; idx++)
                    for (const auto &[ml, mr, x] : mods[idx]) {
                        f.update(ml, mr, x);
                        // fprintf(stderr, "idx=%d, f [%d,%d] += %d\n", idx, ml, mr, x);
                    }
                // fprintf(stderr, "R=%d, [%d,%d] ans[%d] <-- %lld\n", R, ql, qr, id, f.inquire(ql, qr));
                ans[id] = std::max(ans[id], f.inquire(ql, qr));
            }
            f.restore();

            for (int i = mid+1; i <= r; i++)
                for (const auto &[ml, mr, x] : mods[i]) {
                    f.update2(ml, mr, x);
                    // fprintf(stderr, "f2 [%d,%d] += %d\n", ml, mr, x);
                }
        }
    }
    for (int i = 1; i <= q; i++)
        fout << ans[i] << '\n';
}
