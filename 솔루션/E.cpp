#include <bits/stdc++.h>
using namespace std;

int main(){
	int N,Q; cin >> N;
	string S; cin >> S;
	cin >> Q;
	while(Q--){
		int op; cin >> op;
		if(op == 1){
			int a,b; cin >> a >> b; --a,--b;
			set<char> cnt;
			for(int l = a; l <= b; l++) cnt.insert(S[l]);
			cout << cnt.size() << "\n";
		}
		else if(op == 2){
			int a,b,x; cin >> a >> b >> x; --a,--b;
			for(int l = a; l <= b; l++){
				S[l] = (((S[l] - 'a') + x + 26) % 26) + 'a';
			} 
		}
	}
	return 0;
}