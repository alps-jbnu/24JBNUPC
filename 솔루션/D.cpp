#include <iostream>
#include <algorithm>
using namespace std;

int n, m, a, b, ans;
int arr[25];

void func(int idx, int k, int cnt, int turn) {
    ans = max(ans, cnt);
    if (idx == n) return;
    // 성공적인 신호 - 아무 턴이나 와도 되고, 정상적인 신호의 경우
    if (arr[idx] && turn == 0) {
        if (arr[idx] == 1) func(idx + 1, k, cnt + 1, 2);
        else if (arr[idx] == 2) func(idx + 1, k, cnt + 1, 3);
        else if (arr[idx] == 3) func(idx + 1, k, cnt + 1, 1);
    }
    // 성공적인 신호 - 턴과 신호가 맞는 경우
    else if (turn == 1 && arr[idx] == 1) func(idx + 1, k, cnt + 1, 2);
    else if (turn == 2 && arr[idx] == 2) func(idx + 1, k, cnt + 1, 3);
    else if (turn == 3 && arr[idx] == 3) func(idx + 1, k, cnt + 1, 1);
    // 성공적이지 않은 신호 - 턴과 신호가 맞지 않거나, 정상적이지 않은 신호의 경우
    else {
        // 잡아챔
        if (k < m) func(idx + 1, k + 1, cnt, turn); 
        // 잡아채지 않음
        if (arr[idx]) {
            if (arr[idx] == 1) func(idx + 1, k, 1, 2);
            else if (arr[idx] == 2) func(idx + 1, k, 1, 3);
            else if (arr[idx] == 3) func(idx + 1, k, 1, 1);
        }
        else func(idx + 1, k, 0, 0);
    }
}

int main(void) {
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        cin >> a >> b;
        int num = 0;
        if (a == 1 && b == 2) num = 1;
        else if (a == 2 && b == 3) num = 2;
        else if (a == 3 && b == 1) num = 3;
        arr[i] = num;
    }

    func(0, 0, 0, 0);

    cout << ans << '\n';

    return 0;
}