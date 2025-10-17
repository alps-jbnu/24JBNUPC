#include <iostream>
#define fast_io() cin.tie(NULL), cout.tie(NULL), ios_base::sync_with_stdio(false)
using namespace std;

int n, m;
int dp[2][200][5];
// 0-알에서 태어난 경우 1-출아법으로 탄생한 경우. 성인만 저장.
// i+2 또는 i+7을 이용하므로, 108로도 충분함. 널널하게 200잡아도 괜찮음.
// 최대 주기는 5.

int main(){
    fast_io();
    
    cin >> n >> m;
    
    dp[0][4][0]=n;

    for(int i=4; i<=m; i++){
        for(int j=0; j<3; j++){ // 출아법의 주기는 3
            dp[0][i][j]+=dp[0][i-1][(j+1)%3];
        }
        dp[1][i+2][0]+=dp[0][i][0]; // 출아법으로 탄생한 경우 이틀 후, 성년이 됨.


        for(int j=0; j<5; j++){ // 알을 낳는 주기는 5
            dp[1][i][j]+=dp[1][i-1][(j+1)%5];
        }
        dp[0][i+7][0]+=dp[1][i][0]; // 알은 부화 3일+성장 4일.
    }

    int ans=0;

    for(int i=0; i<3; i++){
        ans+=dp[0][m][i];
    }
    for(int i=0; i<5; i++){
        ans+=dp[1][m][i];
    }
    // 모든 성년의 수를 ans에 저장.

    cout << ans << '\n';

    return 0;
}