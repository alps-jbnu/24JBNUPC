#include <bits/stdc++.h>

using namespace std;

int N, x;
int result = 444;

int main() {
    #ifndef ONLINE_JUDGE
    freopen("./input.txt", "r", stdin);
    freopen("./output.txt", "w", stdout);
    #endif

    cin>>N;
    for(int i = 1; i <= N; ++i) {
        cin>>x;
        if(x == 0) result--;
        else result++;
    }

    result %= 4;

    if(result == 0) cout<<"-1";
    else if(result == 1) cout<<"1";
    else if(result == 2) cout<<"1 1";
    else if(result == 3) cout<<"0";

    return 0;
}

 