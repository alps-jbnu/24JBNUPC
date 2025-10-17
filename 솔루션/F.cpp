// 240803 golden-fish afpine_solution.cpp
// O(N log N)
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 505050;

int N, K, result, sum;
int board[MAX_N];
int psum[MAX_N];

void input() {
    cin>>N>>K;
    sum = 0;
    for(int i = 1; i <= N; ++i) {
        cin>>board[i];
        sum += board[i];
    }
}

void psum_preprocessing() {
    for(int i = 1; i <= N; ++i) {
        psum[i] = board[i] + psum[i-1];
    }
}

bool valid(int x) {
    for(int i = 1; i <= N-x+1; ++i) {
        if((psum[i+x-1] - psum[i-1]) < K) return false; 
    }
    return true;
}

void solve() {
    if(sum < K) {
        cout<<"-1";
        return;
    }
    
    psum_preprocessing();

    result = N;

    int l = 1, r = N;
    while(l <= r) {
        int mid = (l + r) / 2;
        if(valid(mid)) {
            result = min(result, mid);
            r = mid - 1;
        }
        else l = mid + 1;
    }

    cout<<result;
}

int main() {
    #ifndef ONLINE_JUDGE
    freopen("./input.txt", "r", stdin);
    freopen("./output.txt", "w", stdout);
    #endif

    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    input();

    solve();

    return 0;
}