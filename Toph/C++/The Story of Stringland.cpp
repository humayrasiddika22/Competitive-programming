// The Story of Stringland

#include <bits/stdc++.h>
using namespace std;

using pii = pair<int,int>;
using ll = long long;

///////// Palindromic tree (Eertree) /////////
struct EerNode {
    int next[26];
    int len;
    int link;
    int occ;
    int first_pos; // index of last char of first occurrence
    EerNode() {
        memset(next, 0, sizeof(next));
        len = 0; link = 0; occ = 0; first_pos = -1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if(!(cin >> S)) return 0;
    int n = (int)S.size();

    // --- Build Eertree ---
    // nodes[1] => root with length -1
    // nodes[2] => root with length 0
    vector<EerNode> nodes;
    nodes.resize(n + 5); // allocate enough
    // We'll manually set sizes as we create nodes
    nodes[1] = EerNode(); nodes[2] = EerNode();
    nodes[1].len = -1; nodes[1].link = 1;
    nodes[2].len = 0; nodes[2].link = 1;
    int sz = 2;
    int last = 2; // points to longest suffix-palindrome of processed prefix

    auto add_char = [&](int pos) {
        int cur = last;
        int c = S[pos] - 'a';
        while (true) {
            int L = nodes[cur].len;
            if (pos - L - 1 >= 0 && S[pos - L - 1] == S[pos]) break;
            cur = nodes[cur].link;
        }
        if (nodes[cur].next[c]) {
            last = nodes[cur].next[c];
            nodes[last].occ++;
            return;
        }
        ++sz;
        nodes[cur].next[c] = sz;
        nodes[sz] = EerNode();
        nodes[sz].len = nodes[cur].len + 2;
        nodes[sz].occ = 1;
        nodes[sz].first_pos = pos;
        last = sz;
        if (nodes[sz].len == 1) {
            nodes[sz].link = 2;
            return;
        }
        int p = nodes[cur].link;
        while (true) {
            int L = nodes[p].len;
            if (pos - L - 1 >= 0 && S[pos - L - 1] == S[pos]) {
                nodes[sz].link = nodes[p].next[c];
                break;
            }
            p = nodes[p].link;
        }
    };

    for (int i = 0; i < n; ++i) add_char(i);

    // Occurrence propagation (not strictly required for this problem but standard)
    for (int v = sz; v > 2; --v) {
        nodes[nodes[v].link].occ += nodes[v].occ;
    }

    // Collect palindromic substrings: nodes 3..sz
    // For each node v, length = nodes[v].len, lastCharIndex = nodes[v].first_pos
    // start = lastCharIndex - len + 1
    vector<pair<int,int>> pals; // (start, length)
    pals.reserve(max(0, sz-2));
    for (int v = 3; v <= sz; ++v) {
        int length = nodes[v].len;
        int lastIndex = nodes[v].first_pos;
        int start = lastIndex - length + 1;
        pals.emplace_back(start, length);
    }

    // If no palindromes (shouldn't happen because single letters exist), handle:
    int m = (int)pals.size();
    // Edge case: if m==0, answer all queries with -1
    // But normally m >= 1.

    // --- Build Suffix Array (doubling with radix/count sort) ---
    // We'll build sa[]: positions sorted by suffixes
    vector<int> sa(n), rankv(n), tmp(n);
    for (int i = 0; i < n; ++i) {
        sa[i] = i;
        rankv[i] = S[i]; // initial rank by char
    }
    for (int k = 1;; k <<= 1) {
        // sort by (rank[i], rank[i+k]) using radix (counting) sort
        int maxr = max(256, n) + 5;
        // sort by second key
        vector<int> cnt(maxr, 0);
        for (int i = 0; i < n; ++i) {
            int key = (i + k < n) ? rankv[i + k] + 1 : 0;
            if (key >= maxr) key = maxr-1;
            cnt[key]++;
        }
        for (int i = 1; i < maxr; ++i) cnt[i] += cnt[i-1];
        vector<int> sa2(n);
        for (int i = n-1; i >= 0; --i) {
            int idx = sa[i];
            int key = (idx + k < n) ? rankv[idx + k] + 1 : 0;
            sa2[--cnt[key]] = idx;
        }
        // now sort by first key
        fill(cnt.begin(), cnt.end(), 0);
        for (int i = 0; i < n; ++i) {
            int key = rankv[i] + 1;
            if (key >= maxr) key = maxr-1;
            cnt[key]++;
        }
        for (int i = 1; i < maxr; ++i) cnt[i] += cnt[i-1];
        for (int i = n-1; i >= 0; --i) {
            int idx = sa2[i];
            int key = rankv[idx] + 1;
            sa[--cnt[key]] = idx;
        }

        // build tmp new ranks
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; ++i) {
            int a = sa[i-1], b = sa[i];
            int ra1 = rankv[a], ra2 = (a + k < n) ? rankv[a + k] : -1;
            int rb1 = rankv[b], rb2 = (b + k < n) ? rankv[b + k] : -1;
            tmp[b] = tmp[a] + (ra1 != rb1 || ra2 != rb2);
        }
        for (int i = 0; i < n; ++i) rankv[i] = tmp[i];
        if (rankv[sa[n-1]] == n-1) break;
    }

    // inverse rank
    vector<int> inv_rank(n);
    for (int i = 0; i < n; ++i) inv_rank[sa[i]] = i;

    // --- Kasai LCP ---
    vector<int> lcp(n-1, 0);
    int h = 0;
    for (int i = 0; i < n; ++i) {
        int r = inv_rank[i];
        if (r == n-1) { h = 0; continue; }
        int j = sa[r+1];
        while (i + h < n && j + h < n && S[i+h] == S[j+h]) ++h;
        lcp[r] = h;
        if (h > 0) --h;
    }

    // --- build RMQ (sparse table) on lcp for range-min queries ---
    int L = (int)lcp.size();
    int LOG = 1;
    while ((1<<LOG) <= max(1, L)) ++LOG;
    vector<vector<int>> st(LOG, vector<int>(max(1,L)));
    for (int i = 0; i < L; ++i) st[0][i] = lcp[i];
    for (int k = 1; k < LOG; ++k) {
        int len = 1<<k;
        int half = len>>1;
        for (int i = 0; i + len - 1 < L; ++i) {
            st[k][i] = min(st[k-1][i], st[k-1][i+half]);
        }
    }
    vector<int> logt(L+2);
    logt[1] = 0;
    for (int i = 2; i <= L+1; ++i) logt[i] = logt[i/2] + 1;

    auto get_lcp_between_suffixes = [&](int a, int b)->int{
        if (a == b) return n - sa[a];
        if (a > b) swap(a,b);
        int l = b - a;
        int k = logt[l];
        return min(st[k][a], st[k][b - (1<<k)]);
    };

    // Helper to get LCP of suffixes starting at i and j
    auto lcp_at = [&](int i, int j)->int{
        if (i==j) return n - i;
        int ri = inv_rank[i], rj = inv_rank[j];
        return get_lcp_between_suffixes(min(ri,rj), max(ri,rj));
    };

    // Comparator for two substrings (i,len1) and (j,len2) lexicographically
    auto substr_less = [&](const pair<int,int> &A, const pair<int,int> &B)->bool {
        int i = A.first, len1 = A.second;
        int j = B.first, len2 = B.second;
        if (i == j && len1 == len2) return false;
        int common = lcp_at(i, j);
        if (common >= min(len1, len2)) {
            return len1 < len2;
        } else {
            char ca = S[i + common];
            char cb = S[j + common];
            return ca < cb;
        }
    };

    // Sort palindromes lexicographically using comparator above
    sort(pals.begin(), pals.end(), [&](const pair<int,int> &A, const pair<int,int> &B){
        return substr_less(A,B);
    });

    // Remove duplicates if any (shouldn't be since eertree gives unique palindromes),
    // but two nodes might map to same (start,len)? No, should be unique. Skip.

    // Answer queries
    int Q; cin >> Q;
    while (Q--) {
        int K; cin >> K;
        if (K <= 0 || K > (int)pals.size()) {
            cout << -1 << '\n';
        } else {
            int stt = pals[K-1].first;
            int len = pals[K-1].second;
            cout << stt+1 << " " << stt+len << '\n';
        }
    }

    return 0;
}
