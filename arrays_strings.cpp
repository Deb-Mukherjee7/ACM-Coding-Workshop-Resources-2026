#include <bits/stdc++.h>
using namespace std;

/*
=====================================================================
  ARRAYS, STRINGS & TIME COMPLEXITY  -  workshop notes + solutions
  Compile: g++ -std=c++17 -O2 arrays_strings_notes.cpp -o notes
=====================================================================

  TIME COMPLEXITY QUICK GUIDE
  ---------------------------
  Rule of thumb: a judge does ~10^8 simple operations per second.
      n <= 10        -> O(n!)         brute force / permutations
      n <= 20        -> O(2^n)        bitmask / subsets
      n <= 500       -> O(n^3)
      n <= 5000      -> O(n^2)
      n <= 10^6      -> O(n log n)    sorting, binary search
      n <= 10^7+     -> O(n)          one pass
  Example: n = 10^5 with an O(n^2) solution = 10^10 operations -> TLE.

  Space complexity = extra memory used (O(1) means a few variables).
*/

// Big arrays go GLOBAL (a local array of ~10^6 ints can overflow the stack).
// Global arrays are zero-initialised automatically.
int g[100];            // all zeros
int g2[5] = {1, 2, 3}; // {1,2,3,0,0}  (rest become 0)
int g3[100] = {};      // all zeros

/* =====================================================================
   PART 1: ARRAYS
   ===================================================================== */

void arrayBasics() {
    // ---- Static array (fixed size, size known at compile time) ----
    int local[5];                    // LOCAL => GARBAGE values, never read before setting!
    fill(local, local + 5, 0);       // safe way to initialise / reset (use fill, not memset, for non-0/-1)
    local[0] = 10;                   // a[i] is O(1): base address + i * sizeof(int)

    // ---- Dynamic array: vector (resizable, the one you'll use 95% of the time) ----
    vector<int> v;                   // empty
    vector<int> v1 = {1, 2, 3, 4};   // with values
    vector<int> v2(5, 3);            // 5 elements, all equal to 3
    vector<int> v3(5);               // 5 zeros

    // ---- Core vector operations ----
    v.push_back(10);                 // O(1) amortized, add at end
    v.pop_back();                    // O(1), remove from end
    // v.size() is O(1) but UNSIGNED -> v.size() - 1 on an empty vector wraps to a huge number!
    int n = (int)v1.size();          // cast to int to be safe
    // v.insert(v.begin(), x) / v.erase(v.begin()) are O(n) - avoid in loops.

    // ---- Ways to loop ----
    for (int i = 0; i < n; i++) cout << v1[i] << " ";   // index loop
    cout << "\n";
    for (int x : v1) cout << x << " ";                  // x is a COPY (read only use)
    cout << "\n";
    for (int &x : v1) x *= 2;                           // &x is a REFERENCE: modifies the original
    for (int &x : v2) { /* e.g. cin >> x; to read input straight into the vector */ }

    // ---- Reading n numbers ----
    // int n; cin >> n; vector<int> a(n); for (int &x : a) cin >> x;

    // ---- Out of bounds (a[-1], a[n]) is undefined behaviour: no error, just wrong output/crash ----
    // ---- Passing to functions: use vector<int>& (reference). By value copies it => O(n) per call ----
}

void stlOnArrays() {
    vector<int> v = {5, 2, 9, 1, 5, 6};

    sort(v.begin(), v.end());                    // ascending, O(n log n)
    sort(v.rbegin(), v.rend());                  // descending (reverse iterators)
    sort(v.begin(), v.end(), [](int a, int b) {  // custom comparator: return true if a should come BEFORE b
        return a > b;                            // descending
    });

    int mx = *max_element(v.begin(), v.end());   // O(n), returns an iterator so we dereference with *
    int mn = *min_element(v.begin(), v.end());
    reverse(v.begin(), v.end());                 // O(n)
    int c  = count(v.begin(), v.end(), 5);       // how many 5s, O(n)
    long long total = accumulate(v.begin(), v.end(), 0LL);  // 0LL => sum is long long (avoids overflow)

    // Dedupe: sort first, then unique + erase
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());

    // Binary search on SORTED data, O(log n)
    auto it = lower_bound(v.begin(), v.end(), 5);   // first element >= 5
    // upper_bound -> first element > 5

    cout << mx << " " << mn << " " << c << " " << total << "\n";
    (void)it;

    // ---- Pairs ----
    pair<int, int> p = {1, 3};                   // p.first = 1, p.second = 3
    vector<pair<int, int>> vp = {{1, 3}, {4, 2}};
    // vp[i].first, vp[i].second
    // Default sort of pairs: by first, then by second.
    // Custom: sort by second, descending
    sort(vp.begin(), vp.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
        return a.second > b.second;
    });
}

/* ---------------------------------------------------------------------
   Q1: Missing number in 1..n.
   Array has n-1 distinct numbers from 1..n. Example: n=4, a={1,2,4} -> 3

   Brute force: for each x in 1..n, scan the array to see if it is there. O(n^2).
   Better (sum formula): expected = n(n+1)/2, answer = expected - actual sum. O(n), O(1).
   n(n+1)/2 can reach ~5*10^11 for n=10^6, so it NEEDS long long.
   (For n up to 10^9 even n*(n+1) ~ 10^18 is borderline: long long max ~ 9.2*10^18.)
   --------------------------------------------------------------------- */
int missingNumber(const vector<int> &a, int n) {
    long long expected = 1LL * n * (n + 1) / 2;   // 1LL * n forces long long BEFORE multiplying
    long long actual = 0;
    for (int x : a) actual += x;
    return (int)(expected - actual);
}
// XOR alternative (no overflow): xor all of 1..n with all array elements; pairs cancel, the missing one remains.
int missingNumberXor(const vector<int> &a, int n) {
    int x = 0;
    for (int i = 1; i <= n; i++) x ^= i;
    for (int v : a) x ^= v;
    return x;
}

/* ---------------------------------------------------------------------
   Q2: Range sum queries. n, q <= 10^5, each query (l, r) 0-indexed, inclusive.
   a = {1,2,4,3,5}   query (2,4) -> 4+3+5 = 12

   Brute force: loop l..r for every query -> O(n*q) = 10^10, TLE.
   Prefix sum: pre[0]=0, pre[i+1] = pre[i] + a[i]   (size n+1)
       a   = 1 2 4 3  5
       pre = 0 1 3 7 10 15
   sum(l..r) = pre[r+1] - pre[l]      -> O(n) build, O(1) per query.
   Total: O(n + q). Use long long for pre.
   --------------------------------------------------------------------- */
vector<long long> buildPrefix(const vector<int> &a) {
    int n = (int)a.size();
    vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
    return pre;
}
long long rangeSum(const vector<long long> &pre, int l, int r) {
    return pre[r + 1] - pre[l];
}

/* ---------------------------------------------------------------------
   Q3: Pair with sum K. n <= 10^6.  Return the indices (or {-1,-1}).

   Brute force (any array): two nested loops, O(n^2). Too slow for 10^6.

   (1) SORTED array -> two pointers, O(n), O(1) space.
       sum too small -> move l right (bigger). sum too big -> move r left (smaller).
       {1,2,3,4,5}, target 8 -> (3,5) i.e. indices 2 and 4.
   --------------------------------------------------------------------- */
pair<int, int> pairSumSorted(const vector<int> &v, int target) {
    int l = 0, r = (int)v.size() - 1;
    while (l < r) {                              // l < r so we never use the same element twice
        long long sum = (long long)v[l] + v[r];  // long long to be safe
        if (sum == target) return {l, r};
        else if (sum < target) l++;
        else r--;
    }
    return {-1, -1};
}

/* (2) UNSORTED array -> hash map (LeetCode "Two Sum"), O(n) average, O(n) space.
       For each x, we need (target - x). If we've already seen it, done.
       Otherwise store x -> index. Sorting would lose original indices (or cost O(n log n)). */
pair<int, int> pairSumUnsorted(const vector<int> &v, int target) {
    unordered_map<int, int> seen;                // value -> index
    for (int i = 0; i < (int)v.size(); i++) {
        int need = target - v[i];
        auto it = seen.find(need);
        if (it != seen.end()) return {it->second, i};
        seen[v[i]] = i;                          // insert AFTER checking so an element can't pair with itself
    }
    return {-1, -1};
}

/* =====================================================================
   PART 2: STRINGS
   ===================================================================== */

void stringBasics() {
    string s = "hello";

    // ---- Input ----
    // cin >> s;        reads ONE word (stops at whitespace)
    // getline(cin, s); reads a WHOLE line
    // Bug: after `cin >> n;` a getline reads the leftover '\n' and returns "".
    //   cin >> n;
    //   cin.ignore();     // throw away the leftover newline
    //   getline(cin, s);

    // ---- Basics ----
    s.size();                  // length, O(1) (s.length() is identical)
    s[0]; s.front(); s.back(); // access, O(1)
    s.push_back('c');          // append a char, O(1) amortized
    s.pop_back();              // remove last char
    s += "abc";                // append, preferred over s = s + "abc" (that one is O(n) every time => O(n^2) in a loop)
    s.empty(); s.clear();

    // ---- Operations ----
    s = "hello world";
    string sub = s.substr(6, 5);         // substr(pos, LEN) -> "world". 2nd arg is a LENGTH, not an end index. O(len)
    size_t pos = s.find("wor");          // returns an INDEX (size_t), NOT an iterator. -> 6
    if (s.find("xyz") == string::npos) { /* not found */ }   // always compare with string::npos, never -1 or 0
    reverse(s.begin(), s.end());         // O(n)
    sort(s.begin(), s.end());            // O(n log n)
    // s.erase(pos, len), s.insert(pos, "xyz") are O(n)
    // s1 == s2, s1 < s2 -> lexicographic comparison, costs O(length)
    (void)sub; (void)pos;

    // ---- Conversions ----
    int x = stoi("123");                 // string -> int
    long long y = stoll("123456789012"); // string -> long long
    string t = to_string(123);           // number -> string
    (void)x; (void)y; (void)t;

    // ---- Characters are integers ----
    // 'a' = 97, 'A' = 65, '0' = 48
    char ch = 'd';
    int idx = ch - 'a';                  // 3  (index into a size-26 frequency array)
    char back = (char)('a' + idx);       // 'd'
    int digit = '7' - '0';               // 7
    // isalpha, isdigit, isalnum, islower, isupper, tolower, toupper
    // Trap: 'a' + 'b' is an int; "a" + "b" does not compile; string("a") + "b" is fine.
    (void)back; (void)digit;

    // ---- Split a line into words ----
    stringstream ss("the sky is blue");
    string word;
    while (ss >> word) { /* word = "the", "sky", ... */ }

    // ---- Frequency array: the most useful string trick ----
    int freq[26] = {};
    for (char c : string("banana")) freq[c - 'a']++;     // freq['a'-'a']=3, freq['b'-'a']=1, freq['n'-'a']=2
}

/* ---------------------------------------------------------------------
   Q1 (strings): Palindrome check.
   Two pointers from both ends, compare s[l] and s[r]. O(n) time, O(1) space.
   Version A: exact match.   Version B: ignore case and non-alphanumeric chars.
   Use int for indices so r = size-1 doesn't wrap on an empty string.
   --------------------------------------------------------------------- */
bool isPalindrome(const string &s) {
    int l = 0, r = (int)s.size() - 1;
    while (l < r) {
        if (s[l] != s[r]) return false;
        l++; r--;
    }
    return true;
}
bool isPalindromeClean(const string &s) {
    int l = 0, r = (int)s.size() - 1;
    while (l < r) {
        while (l < r && !isalnum((unsigned char)s[l])) l++;   // skip junk on the left
        while (l < r && !isalnum((unsigned char)s[r])) r--;   // skip junk on the right
        if (tolower((unsigned char)s[l]) != tolower((unsigned char)s[r])) return false;
        l++; r--;
    }
    return true;
}

/* =====================================================================
   MAIN: runs the examples
   ===================================================================== */
int main() {
    ios::sync_with_stdio(false);   // faster cin/cout
    cin.tie(nullptr);

    // g[] is global -> zeros. A local `int a[100];` would hold garbage.
    cout << "global g[0] = " << g[0] << "\n";

    arrayBasics();
    stlOnArrays();

    // Array Q1
    vector<int> a1 = {1, 2, 4};
    cout << "Missing (sum) : " << missingNumber(a1, 4) << "\n";      // 3
    cout << "Missing (xor) : " << missingNumberXor(a1, 4) << "\n";   // 3

    // Array Q2
    vector<int> a2 = {1, 2, 4, 3, 5};
    vector<long long> pre = buildPrefix(a2);                          // 0 1 3 7 10 15
    cout << "sum(2,4) = " << rangeSum(pre, 2, 4) << "\n";             // 12
    cout << "sum(0,4) = " << rangeSum(pre, 0, 4) << "\n";             // 15

    // Array Q3
    vector<int> sorted = {1, 2, 3, 4, 5};
    auto p1 = pairSumSorted(sorted, 8);
    cout << "sorted pair   : " << p1.first << " " << p1.second << "\n";   // 2 4
    vector<int> unsorted = {4, 1, 5, 3, 2};
    auto p2 = pairSumUnsorted(unsorted, 8);
    cout << "unsorted pair : " << p2.first << " " << p2.second << "\n";   // 2 3

    stringBasics();

    // String Q1
    cout << isPalindrome("racecar") << " " << isPalindrome("hello") << "\n";               // 1 0
    cout << isPalindromeClean("A man, a plan, a canal: Panama") << "\n";                    // 1
    return 0;
}