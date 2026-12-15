/*
================================================================
 アルゴリズム・データ構造まとめ
 ライブラリ:https://github.com/gokucuber/AtCoder-my-Lib.git
 全部 0-indexed、区間は半開区間 [l, r) で書いている
================================================================
 1. 全探索
 2. 二分探索
 3. 累積和・imos・尺取り
 4. 座標圧縮・ランレングス圧縮
 5. 区間スケジューリング・イベントソート
 6. データ構造(BIT・セグ木・Union-Find)
 7. グラフ
 8. 数学(modint・逆元・二項係数)
 9. 数論(素数判定・素因数分解・約数列挙・エラトステネスの篩)
10. その他(二次元累積和・二次元imos・90度回転・桁和・符号)
11. 幾何(距離・円・角度・外積)
================================================================

【スニペット一覧】prefix を打つと展開される(本体は lib/snippets/cpp.code-snippets)
 テンプレート  abc(AtCoder)、ahc(焼きなまし)
 全探索        bitall(bit全探索)、perm(順列全探索)
 二分探索      bs(めぐる式。meguru(ok, ng, 判定関数))
 数列          zaatsu(座標圧縮)、rle(ランレングス圧縮)、shaku(尺取り)、inversion(転倒数)
               imos2d(二次元累積和・二次元imos)
 データ構造    seg(セグ木の op / e)、uf(自作 Union-Find)
 グラフ        bfs、bfs01、dij(ダイクストラ)、wf(ワーシャルフロイド)、diameter(木の直径)
               cycle(サイクル検出)、fg(Functional Graph)、dbl(ダブリング)
 数学          modcomb(nCr)、is_prime、prime_factorize、get_divisors、sieve
 その他        rot90(90度回転)、dsum(桁和)、sgn(符号)
 ※ どのスニペットも先頭のコメントに「計算量・使い方・注意」を書いてある
 ※ abc テンプレートのマクロ(ll, vl, vvl, pl, rep, reps, nall)を前提にしている
*/

/*
================================================================
 1. 全探索
================================================================
【bit全探索】O(2^N × N)
    rep(bits, 1LL << n)
    {
        rep(i, n)
        {
            if (bits >> i & 1) { // i番目を選ぶ
            }
        }
    }
・シフトは 1 << n より 1LL << n が安心
・__builtin_popcountll(bits) で立っているビットの数(選んだ個数)。条件判定や枝刈りに使える
・上位ビットから文字に割り当てると、勝手に辞書順になって嬉しいことがある

【順列全探索】O(N! × N)
    sort(nall(v));   // ソート済みが必須!
    do {
        // v が1つの順列
    } while (next_permutation(nall(v)));
・制約が 10 くらいまでなら 10! でいける

【n^k 全探索(DFS)】
    vl cur;
    auto dfs = [&](auto self) -> void
    {
        if ((ll)cur.size() == k) { // k 個選び終わった
            return;
        }
        rep(i, n)
        {
            cur.push_back(i);
            self(self);
            cur.pop_back();   // 戻ってきたら消して次の選択肢へ(バックトラック)
        }
    };
    dfs(dfs);
*/

/*
================================================================
 2. 二分探索
================================================================
【めぐる式二分探索】O(log(範囲))
    auto is_ok = [&](ll mid) -> bool { return true; };   // mid が条件を満たすか
    ll ok = 1e18;   // 絶対に条件を満たす値
    ll ng = -1;     // 絶対に条件を満たさない値
    while (abs(ok - ng) > 1)
    {
        ll mid = ng + (ok - ng) / 2;   // オーバーフロー対策の書き方
        if (is_ok(mid)) ok = mid;
        else ng = mid;
    }
    // ok が答え
・決め打ち二分探索(答えで二分探索):条件を判定関数にして、求めたい値で二分探索する
  「最小値の最大化」→「全部 x 以上にできるか」を判定して、x を最大化

【lower_bound / upper_bound】ソート済みの配列に使う!
・lower_bound(nall(v), x):x 以上が最初に出る場所
・upper_bound(nall(v), x):x より大きいが最初に出る場所
・- v.begin() で添字になる
・値が [a, b] に入る個数 = upper_bound(nall(v), b) - lower_bound(nall(v), a)
・見つからないと v.end() が返る。1個前を見るときは先頭の例外処理も忘れずに
・set は s.lower_bound(x)(メンバ関数)を使う。std::lower_bound を set に使うと遅い
*/

/*
================================================================
 3. 累積和・imos・尺取り
================================================================
【累積和】前計算 O(N)、区間和 O(1)
    vl s(n + 1, 0);
    rep(i, n) s[i + 1] = s[i] + a[i];
    // [l, r) の和 = s[r] - s[l]
・a[1] から a[3] まで(0-indexed)の和は s[4] - s[1]
・区間 (l, r] として見ると、和は s[r] - s[l]。s[0] = 0 が「先頭から始まる区間」の左端になる
・余りを持ちながら引き算するときは (s[i] - s[j] + MOD) % MOD
  例)直前 K 個の和を使う DP を、余りを持った累積和で書く
    rep(i, n + 1)
    {
        if (i < k) a[i] = 1;
        else a[i] = (s[i] - s[i - k] + MOD) % MOD;   // + MOD しないと負になる
        s[i + 1] = (s[i] + a[i]) % MOD;
    }

【二次元累積和】スニペット "imos2d"(詳しくは「10. その他」)
・配列のサイズは +2 くらい余分に作る(制約が 1000 なら 1020 × 1020 くらい)
・query(i, j, k + 1, l + 1) のように右下は +1
・入力が 1-indexed で「i 行目から j 行目、c 列目だけ」なら query(i - 1, c - 1, j, c, grid)

【imos法】O(N + M)
・区間が始まるところに +1、区間が終わるところの「次」に −1
・最後に前から累積和を取る(前の人数 + 入った人数 − 出た人数)
・+1 とは限らない。足したい量を置けばいい

【BIT で imos】区間に x を足す・1点の値を聞く(遅延セグ木いらない)
    fenwick_tree<ll> fw(n + 1);
    fw.add(l, x); fw.add(r, -x);   // [l, r) に x を足す
    ll v = fw.sum(0, i + 1);       // i 番目の値

【尺取り】O(N)
・使える条件:「区間を縮めても条件を満たし続ける」
  例)和が X 以下(A_i ≥ 0)、種類数が K 以下、最大 − 最小が K 以下
  ダメな例)負の数ありの和、「L 以上」の条件
・左端 l を固定して、右端 r を伸ばせるだけ伸ばす。l から始まる区間は r − l 個
・r は戻さない(l を進めても、さっきの r までは条件を満たすので続きから伸ばす)
    ll r = 0, sum = 0, ans = 0;
    rep(l, n)
    {
        while (r < n && sum + a[r] <= X) { sum += a[r]; r++; }
        ans += r - l;
        if (r == l) r++;      // a[l] 単体でもダメなとき、r も一緒に進める
        else sum -= a[l];     // l を区間から外す
    }
・「L 以上 R 以下」は f(R) − f(L−1) に分けて、それぞれ尺取り
・r の範囲制限(r < n)を忘れない
・while の中に while があると O(N^2) に見えるけど、内側のポインタが 0 に戻らないなら
  全体で1回ずつしか進まないので O(N + Q)。尺取りが速いのはこれ

【2ポインタで個数を数える尺取り】(a はソート済み)
・条件を満たす右端が [r1, r2) になるので r2 − r1 で個数が出る
    ll r1 = 0, r2 = 0, res = 0;
    for (ll l = 0; l + 1 < n; l++)
    {
        r1 = max(r1, l + 1); r2 = max(r2, l + 1);
        while (r1 < n && a[r1] - a[l] < k) r1++;
        while (r2 < n && a[r2] - a[l] <= k) r2++;
        res += r2 - r1;   // a[r] - a[l] == k になる r の個数
    }

【累積min・累積max】
・前からと後ろからの両方を持つと、区間を2つに分けたときのそれぞれの min / max が O(1)
・初期値(端の値)の設定に注意
*/

/*
================================================================
 4. 座標圧縮・ランレングス圧縮
================================================================
【座標圧縮】値を、大小関係を保ったまま 0, 1, 2, … の番号に置き換える
    vl vals = a;
    sort(nall(vals));
    vals.erase(unique(nall(vals)), vals.end());
・unique は重複を後ろに寄せて「重複が始まる位置」を返すだけ。erase とセットで使う
・vals は「値 → 番号」の辞書。値 → 番号は lower_bound、番号 → 値は vals[i]
・使い方1:配列を全部番号に書き換える(扱う値が全部配列の中の値のとき)
    rep(i, n) a[i] = lower_bound(nall(vals), a[i]) - vals.begin();
・使い方2:必要なときに番号を出す(配列にない値でも範囲を聞きたいとき)
    auto id = [&](ll x) { return lower_bound(nall(vals), x) - vals.begin(); };
・目的1:値がでかすぎて配列の添字にできないので、番号にする(大小関係はいらない)
・目的2:値の範囲を扱いたい(BIT やセグ木で「x 以上 y 以下」を数える)
・BIT と組み合わせると「値ごとの出現回数」の表が作れる(転倒数など)

【ランレングス圧縮】連続する同じものを (値, 個数) のペアにする
    vector<pair<char, ll>> res;
    for (char c : s)
    {
        if (!res.empty() && res.back().first == c) res.back().second++;
        else res.push_back({c, 1});
    }
・empty() 判定を先に書かないと RE
*/

/*
================================================================
 5. 区間スケジューリング・イベントソート
================================================================
【区間スケジューリング】重ならないように選べる区間の最大数
・右端 r で昇順ソートして、前から重ならないものを貪欲に取る
  (右に最大限余白を残すようにしているので最適)

【イベントソート】
・区間を「変化が起きる瞬間」に分解する(始まりで入る、終わりで出る)
・<時間, 位置, 変化量> みたいなタプルで持って、時間でソートして順に状態を更新
    vector<tuple<ll, ll, ll>> event;
    sort(nall(event));
    for (const auto &[t, x, d] : event) { }
・「D 秒以上その区間にいる人だけ」みたいな条件は、終了時刻を −D するとうまくいく
*/

/*
================================================================
 6. データ構造
================================================================
【BIT(fenwick_tree)】1点に足す・区間和 が O(log N)
    fenwick_tree<ll> fw(n);   // 全部 0 で初期化される
    fw.add(p, x);             // p 番目に x を足す
    fw.sum(l, r);             // [l, r) の和
・サイズを指定しないと長さ 0 になる
・転倒数(前に出てきた、自分より大きい値の個数を足す)
    // a を座標圧縮して、K を種類数とする
    rep(i, n) { ans += fw.sum(a[i] + 1, K); fw.add(a[i], 1); }   // 数えてから入れる

【セグ木(segtree)】型・まとめ方 op・単位元 e を渡して作る
    ll op(ll a, ll b) { return max(a, b); }   // main の外に書く
    ll e() { return -(ll)4e18; }              // 何とまとめても変わらない値
    segtree<ll, op, e> seg(n);   // 全部 e() で初期化
    segtree<ll, op, e> seg(a);   // 配列から作る
    seg.set(p, x);      // p 番目を x に「書き換え」(足すじゃない!)
    seg.get(p);         // p 番目の値
    seg.prod(l, r);     // [l, r) をまとめた値
    seg.all_prod();     // 全体をまとめた値
    ll r = seg.max_right(l, [&](ll m) { return m < v; });
    // l から右に伸ばして、条件が true のままでいられる一番右(半開区間の r)
    // この例:[l, r) の max が v 未満のあいだ伸ばす → 初めて v 以上を含む位置が r
・max_right / min_left の条件は「f(e()) が true」「単調」が必要
・モノイドの条件:結合法則が成り立つ、単位元がある(交換法則はいらない)
・pair で複数の情報を持てる({最大, 最小} など)
・単位元にしたい値が単位元として振る舞うように、op の先頭で特別扱いする
    if (a == E) return b;
    if (b == E) return a;

【Union-Find(dsu)】
    dsu uf(n);            // 最初は全員バラバラ
    uf.merge(a, b);       // a と b を同じグループに
    uf.same(a, b);        // 同じグループなら true
    uf.leader(a);         // a のグループの代表
    uf.size(a);           // a のグループの人数
    uf.groups();          // グループごとのリスト(遅いので何度も呼ばない)
・連結成分の数
    ll cnt = uf.groups().size();
    // 辺を足しながら追うとき
    ll cnt = n;
    if (!uf.same(a, b)) { uf.merge(a, b); cnt--; }
・グリッドは (r, c) を r * w + c の1つの値にして使う
*/

/*
================================================================
 7. グラフ
================================================================
【BFS】O(N + M)。辺の重みが全部同じなら最短距離
    vl dist(n, -1);
    queue<ll> q;
    dist[0] = 0; q.push(0);
    while (!q.empty())
    {
        ll v = q.front(); q.pop();
        for (auto nv : G[v])
        {
            if (dist[nv] != -1) continue;   // 発見済みはスルー
            dist[nv] = dist[v] + 1;
            q.push(nv);
        }
    }
・無向グラフは G[a] と G[b] の両方に push_back、有向グラフは片方だけ
・グリッドはそのままグラフとして BFS できる
・BFS は近い順に広がっていくので、答えがスタートから近いところにあるときに強い
  (逆に DFS は一本道を深く進むので、探索空間が広くても使える)

【01-BFS】コストが 0 か 1 のとき
・dist は INF(1LL << 60 など)で初期化
・deque にコスト 0 なら先頭、コスト 1 なら後ろに追加
・一度見た頂点でも、距離が短くなるなら更新する
    if (dist[v] + e.leng < dist[e.to])
    {
        dist[e.to] = dist[v] + e.leng;
        if (e.leng == 0) deq.push_front(e.to);
        else deq.push_back(e.to);
    }

【DFS】O(N + M)
    vector<bool> seen(n, false);
    auto dfs = [&](auto self, ll v) -> void
    {
        seen[v] = true;
        for (auto nv : G[v]) if (!seen[nv]) self(self, nv);
    };
・木なら親に戻らなければいいので seen はいらない(if (nv == parent) continue;)
・初期化し直しは assign(n, -1) など

【ダイクストラ】O(M log N)。重みが 0 以上の最短路。スニペット "dij"
・priority_queue から取り出した時点で、その頂点の最短距離が確定する
  (未確定の頂点を経由すると、重みが 0 以上なのでそれより短くならない)
・取り出した d が dist[v] より大きければ古い情報なのでスキップ
・2点を経由するなら、始点と終点から2回やって足す
・負の辺があるならベルマンフォード

【ワーシャルフロイド】O(N^3)。全点対の最短路
    rep(k, n) rep(i, n) rep(j, n) dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
・k が一番外側!

【木の直径】
① 適当な頂点から BFS して、一番遠い頂点を見つける
② その頂点から BFS して、一番遠い頂点までの距離が直径

【サイクル検出・復元】有向グラフからサイクルを1つ探す
    ll cycle_dfs(const vvl &G, ll v, vl &history, vector<bool> &seen, vector<bool> &finished)
    {
        seen[v] = true;
        history.push_back(v);
        for (auto nv : G[v])
        {
            if (finished[nv]) continue;
            if (seen[nv]) return nv;   // 探索中の頂点に戻った → サイクル
            ll pos = cycle_dfs(G, nv, history, seen, finished);
            if (pos != -1) return pos;
        }
        finished[v] = true;
        history.pop_back();
        return -1;
    }
    vl reconstruct(ll pos, vl &history)   // history から pos までを取り出す
    {
        vl res;
        while (!history.empty())
        {
            ll v = history.back();
            history.pop_back();
            res.push_back(v);
            if (v == pos) break;
        }
        reverse(nall(res));
        return res;
    }
    // 使い方
    vector<bool> seen(n, false), finished(n, false);
    vl history, cycle;
    rep(s, n)
    {
        if (seen[s]) continue;
        ll pos = cycle_dfs(G, s, history, seen, finished);
        if (pos != -1) { cycle = reconstruct(pos, history); break; }
    }
    // cycle が空なら DAG

【SCC(強連結成分分解)】O(N + M)
・有向グラフを「お互いに行き来できる頂点のグループ」に分ける
  (無向グラフの連結成分は Union-Find、有向グラフで行き来できる成分は SCC)
・各グループを1点に潰すと、必ず DAG になる → サイクルのあるグラフを DAG にして考える道具
    scc_graph g(n);
    g.add_edge(a, b);        // a → b
    auto groups = g.scc();   // vector<vector<int>>
・groups はトポロジカル順(グループ間の辺は必ず前 → 後ろ)。グループ内の順番に意味はない
・トポロジカルソート:DAG の頂点を、すべての辺 u → v で u が v より前に来るように並べること

【functional graph】各頂点から矢印が1本(v → nxt[v])
・各連結成分にサイクルがちょうど1つあって、木がサイクルに向かって生えている形
    struct FunctionalGraph
    {
        int n;
        vector<int> nxt;
        vector<int> cid;     // そのサイクルの番号(連結成分ごとに1つ)
        vector<int> depth;   // サイクルに入るまでの手数(サイクル上なら0)
        vector<int> root;    // サイクルに入ったときの頂点
        vector<int> pos;     // サイクル上の頂点の、サイクル内の位置(それ以外は-1)
        vector<vector<int>> cycles;   // 各サイクルの頂点列(矢印の向き順)

        FunctionalGraph(const vector<int> &p)
            : n(p.size()), nxt(p), cid(n, -1), depth(n, -1), root(n, -1), pos(n, -1)
        {
            // 1. サイクルを見つける(一本道を辿る)
            vector<int> walk(n, -1);
            for (int s = 0; s < n; s++)
            {
                if (walk[s] != -1) continue;
                int v = s;
                while (walk[v] == -1) { walk[v] = s; v = nxt[v]; }
                if (walk[v] == s)   // 今回の歩きで通った頂点にぶつかった → 新しいサイクル
                {
                    int id = cycles.size();
                    cycles.push_back({});
                    int u = v;
                    do {
                        pos[u] = cycles[id].size();
                        cid[u] = id; depth[u] = 0; root[u] = u;
                        cycles[id].push_back(u);
                        u = nxt[u];
                    } while (u != v);
                }
            }
            // 2. サイクルから逆向きに BFS して、深さと入口を伝える
            vector<vector<int>> rg(n);
            for (int i = 0; i < n; i++) rg[nxt[i]].push_back(i);
            queue<int> q;
            for (int i = 0; i < n; i++) if (depth[i] == 0) q.push(i);
            while (!q.empty())
            {
                int v = q.front(); q.pop();
                for (int u : rg[v])
                {
                    if (depth[u] != -1) continue;
                    depth[u] = depth[v] + 1;
                    root[u] = root[v];
                    cid[u] = cid[v];
                    q.push(u);
                }
            }
        }
        int cycle_len(int v) const { return cycles[cid[v]].size(); }
    };

【ダブリング】「1回動くと次はどこか」が決まっているとき、K 回先を O(log K) で
・up[0][v] = 1回動いた先、up[k+1][v] = up[k][up[k][v]](2^k 回 + 2^k 回 = 2^(k+1) 回)
・読む表と書く表を分ける(同じ表を上書きしない)
・K 回先は、K を2進数にして、立っているビット k の表 up[k] だけ順に使う
  例)13 = 8 + 4 + 1 → up[0], up[2], up[3] を1回ずつ引く
  (繰り返し二乗法と同じ発想。「掛ける」が「移動先をたどる」に変わっただけ)
・前計算 O(N log K)、1回の問い合わせ O(log K)
・使いどころ:K が 10^18 とか / 「十分たくさん動いたあと」が欲しい / LCA
    struct Doubling
    {
        int n, LOG;
        vector<vector<int>> up;   // up[k][v] = v から 2^k 回動いた先

        Doubling(const vector<int> &nxt, long long maxK) : n(nxt.size())
        {
            LOG = 1;
            while ((1LL << LOG) <= maxK) LOG++;
            up.assign(LOG, vector<int>(n));
            up[0] = nxt;
            for (int k = 0; k + 1 < LOG; k++)
                for (int v = 0; v < n; v++)
                    up[k + 1][v] = up[k][up[k][v]];   // 別の表に書くので上書きの心配なし
        }
        int kth(int v, long long K) const   // v から K 回動いた先(K <= maxK)
        {
            for (int k = 0; k < LOG; k++)
                if (K >> k & 1) v = up[k][v];
            return v;
        }
    };
*/

/*
================================================================
 8. 数学
================================================================
【modint】「〜で割った余り」の問題
    using mint = modint998244353;     // MOD が 998244353
    using mint = modint1000000007;    // MOD が 10^9 + 7
    mint a = 10;      // long long からも作れる(自動で余りを取る)
    mint b = -1;      // 負の数も OK(MOD − 1 になる)
    a + b, a - b, a * b, a / b   // 割り算も OK(中で逆元を使う)
    a += 3; a *= b;
    a.pow(n);         // a^n(繰り返し二乗法)O(log n)
    a.inv();          // a の逆元
    a.val();          // 中身を取り出す(出力はこれ!)
・cin >> mint はできない。ll で受け取ってから入れる

【mod の逆元】
・和・差・積は途中で mod を取っていいが、割り算はそのままだとダメ
  例)12 / 3 ≡ 4 (mod 7) だけど、12 ≡ 5 なので 5 / 3 は割り切れない
・そこで「割る」を「逆元を掛ける」に変える
  逆元:a x ≡ 1 (mod m) となる x(a と m が互いに素のとき)
  例)3 x ≡ 1 (mod 7) → x = 5。12 / 3 ≡ 5 × 5 = 25 ≡ 4 (mod 7)
・フェルマーの小定理:p が素数なら a^(p−1) ≡ 1 (mod p)
  → a × a^(p−2) ≡ 1 なので、a の逆元は a^(p−2)(繰り返し二乗法で O(log p))
・nCr = n! / (r! (n−r)!) を mod で計算するときに使う
・足し算だけの DP なら逆元はいらない

【負の mod】
・C++ の % は負の数を返す(-3 % 7 は -3)
・(a % m + m) % m で 0 〜 m−1 に直す。引き算のあとは (a - b + MOD) % MOD

【その他】
・gcd(a, b)、lcm(a, b) は標準ライブラリにある
・10 進数 → m 進数
    string res = "";
    do { res = (char)(n % m + '0') + res; n /= m; } while (n);

【二項係数 nCr を mod で】スニペット "modcomb"
・nCr = n! / (r! (n−r)!)。割り算があるので、逆元を掛ける形にする
・fact[i] = i!、finv[i] = 1 / i! を最初に前計算 O(N) しておくと、1回 O(1) で出せる
    fact[i] = fact[i−1] × i
    finv[n] = fact[n] の逆元(ここだけ繰り返し二乗法)
    finv[i−1] = finv[i] × i   (1 / (i−1)! = 1 / i! × i なので、後ろから O(1) ずつ出せる)
・nPr = n! / (n−r)!(選んで並べる)
・nHr = (n+r−1)Cr(n 種類から重複を許して r 個選ぶ)。H を使うなら 2N くらいの大きさで作る
・r < 0 や r > n のときは 0 を返すようにしておくと、場合分けが楽
・MOD が素数のときだけ使える(998244353 も 10^9+7 も素数)
*/

/*
================================================================
 9. 数論
================================================================
【素数判定】O(√N)  スニペット "is_prime"
・n が合成数なら、√n 以下の約数が必ずある(a × b = n で両方 √n より大きいことはない)
・だから 2 〜 √n で割り切れるかだけ調べればいい。ループ条件は i * i <= n(sqrt は誤差が怖い)

【素因数分解】O(√N)  スニペット "prime_factorize"
・小さい方から、割れるだけ割る(12 → 2 で2回、3 で1回 → {2, 2, 3})
・割っていくと n が小さくなるので、i * i <= n の条件で自然に止まる
・最後に 1 より大きい数が残ったら、それも素数(√N より大きい素因数は高々1個)
・「同じ素因数が何個あるか」が欲しいなら、結果をランレングス圧縮するか map で数える

【約数全列挙】O(√N)  スニペット "get_divisors"
・i が約数なら n / i も約数 → ペアで見つかるので、i は √n まで調べれば十分
・i * i == n のときは i と n / i が同じなので、2回入れない
・最後にソートすると小さい順になる
・10^12 くらいまでなら √N = 10^6 なので余裕

【エラトステネスの篩】O(N log log N)  スニペット "sieve"
・N 以下の素数を全部列挙する。N ≤ 10^7 くらいまで(配列を N 個作るので)
・2 から順に、まだ消えていない数(= 素数)の倍数を全部消していく
・i の倍数は i * i から消せばいい(それより小さい倍数は、もっと小さい素数ですでに消えている)
・素数判定をたくさんやるなら、1回ずつ √N でやるより篩で前計算した方が速い
*/

/*
================================================================
10. その他
================================================================
【二次元累積和・二次元imos】スニペット "imos2d"
・data は (h + 2) × (w + 2) で作る。中で添字を +1 ずらしているので、0 行目と 0 列目は番兵
・二次元累積和として使う
    add(x, y, z) でマス (x, y) に値を入れる → build(data) を1回 → query で長方形の和
    query(sx, sy, gx, gy) は長方形 [sx, gx) × [sy, gy) の和(右下は含まない)
    マス (i, j) から (k, l) まで両端を含めるなら query(i, j, k + 1, l + 1, data)
・二次元imos として使う
    add4(x1, y1, x2, y2, z) で長方形 [x1, x2) × [y1, y2) に z を足す予約 → build(data) を1回
    そのあと、マス (i, j) の値は data[i + 1][j + 1]
・仕組み:imos は「左上に +z、右上と左下に −z、右下に +z」を置いて二次元の累積和を取る
  累積和を取ると、+z が右と下に広がって、−z で打ち消されて、ちょうど長方形の中だけ z になる
・build の式:data[i][j] += 左 + 上 − 左上(左上は2回足されるので1回引く)
・query の式:右下 − 右上 − 左下 + 左上(包除原理)

【Union-Find(自作版)】スニペット "uf"
・普段は ACL の dsu でいい。中身を改造したいとき(重み付きなど)や、仕組みの確認用
・par[x] < 0 なら x は根で、−par[x] がそのグループの大きさ。そうでなければ par[x] が親
・経路圧縮:root を辿るついでに par[x] = root(par[x]) で親を根に直接つなぎ直す
・union by size:小さいグループを大きいグループの下につなぐ(木が深くならない)
・この2つでほぼ O(1)

【90度回転】スニペット "rot90"
・時計回りに回すと、マス (i, j) は (j, H − 1 − i) に移る。H × W が W × H になる
・新しい配列に書くので、元の値を上書きして壊す心配はない
・反時計回りは、時計回りを3回

【桁和】スニペット "dsum"
・n % 10 で一番下の桁、n /= 10 で一番下の桁を消す。これを n が 0 になるまで

【符号】スニペット "sgn"
・正なら 1、負なら −1、0 なら 0
・移動前 x、移動後 y で 0 をまたいだかは sgn(x) * sgn(y) < 0(x * y < 0 だとオーバーフローの危険)
*/

/*
================================================================
11. 幾何
================================================================
【距離】
・マンハッタン距離は |x1 − x2| + |y1 − y2|(それぞれに abs)
・ユークリッド距離は、比べるだけなら2乗のまま比べる(sqrt の誤差を避ける)

【2つの円が共有点を持つ条件】
・中心間の距離を D とすると、|r1 − r2| ≤ D ≤ r1 + r2
・整数のまま判定するなら、全部2乗して (r1 − r2)^2 ≤ D^2 ≤ (r1 + r2)^2

【角度】atan2(y, x) で原点から見た偏角(ラジアン、−π 〜 π)
    atan2(0, 1);    //  0      右
    atan2(1, 0);    //  π/2    上
    atan2(0, -1);   //  π      左
    atan2(-1, 0);   // -π/2    下
    atan2(1.0L, 2.0L);   // long double で計算すると精度が高い
・原点からの角度でソートするのが偏角ソート
・atan(y / x) は x = 0 で壊れるし、向きもわからないので atan2 を使う

【外積】
・ベクトル (x1, y1) と (x2, y2) の外積は x1 * y2 − y1 * x2
・外積が 0 なら平行(2次元)。正なら反時計回り、負なら時計回り
・整数のまま計算できるので、角度の比較を誤差なしでやりたいときに便利

【その他】
・3点を通る円の中心は、2本の垂直二等分線の交点(外心)
・同じ中心を持つ円は concentric(同心円)
・座標が 0.5 刻みなら、全部2倍して整数で扱う
*/
