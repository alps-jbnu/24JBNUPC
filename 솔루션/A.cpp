#include <bits/stdc++.h>
using namespace std;

int main(){
	ios::sync_with_stdio(false); cin.tie(0);cout.tie(0);
	int cnt = 0;
	for(int i = 0; i < 7; i++){
		int t; cin >> t; cnt += t;
	}
	cout << cnt << endl;
	return 0;
}