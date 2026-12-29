// Second implementation, deliberately different from count148.c:
// plain DFS over denominators; the last two terms are counted by iterating
// x and testing whether y is an integer (no divisor enumeration, no MITM,
// no tracked factorisation).
// Usage: verify2 K d1 d2 d3   -> count of completions with that prefix
#include <stdio.h>
#include <stdlib.h>
typedef __int128 i128;
static long long sols = 0;
static i128 gcd128(i128 a, i128 b){ while(b){ i128 t=a%b; a=b; b=t; } return a; }
static void dfs(i128 a, i128 b, long long mind, int terms){
    if(terms == 2){
        long long lo = (long long)(b/a) + 1; if(lo < mind) lo = mind;
        long long hi = (long long)(2*b/a);
        for(long long x = lo; x <= hi; x++){
            i128 den = a*x - b;
            if(den > 0 && (b*x) % den == 0){
                i128 y = b*x/den;
                if(y > x) sols++;
            }
        }
        return;
    }
    long long lo = (long long)(b/a) + 1; if(lo < mind) lo = mind;
    long long hi = (long long)((i128)terms*b/a);
    for(long long d = lo; d <= hi; d++){
        i128 na = a*d - b, nb = b*d, g = gcd128(na, nb);
        dfs(na/g, nb/g, d+1, terms-1);
    }
}
int main(int argc, char** argv){
    int k = atoi(argv[1]);
    i128 a = 1, b = 1; long long mind = 2;
    for(int i = 2; i < argc; i++){
        long long d = atol(argv[i]);
        i128 na = a*d - b, nb = b*d, g = gcd128(na, nb);
        a = na/g; b = nb/g; mind = d+1;
    }
    dfs(a, b, mind, k - (argc-2));
    printf("%lld\n", sols);
    return 0;
}
