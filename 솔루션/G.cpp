#include<stdio.h>
#include<vector>
#include<algorithm>
using namespace std;
using lld = long long int;

#define mod 1000000007
lld fibo[1000009];
lld expp(lld p, lld q) {
	lld r = 1;
	lld z = p;
	while (q) {
		if (q & 1) { r = (r * z) % mod; }
		q >>= 1;
		if (q) { z = (z * z) % mod; }
	}
	return r;
}
lld n, m;
lld res_me[1000009];
lld hashed_res_me;

int mobi[1000009];
vector<int> mobi_ilist;
void process() {
	fibo[0] = 0;
	fibo[1] = 1;
	for (int i = 2; i <= n; i++) {
		fibo[i] = (fibo[i - 1] + fibo[i - 2]) % mod;
	}
	for (int i = 1; i <= n; i++) {
		fibo[i] = expp(fibo[i], m);
		res_me[i] = 0;
	}
	for (int i = 1; i <= n; i++) {
		mobi[i] = 0;
	}
	mobi[1] = 1;
	mobi_ilist.clear();
	for (int i = 2; i <= n; i++) {
		mobi[i] = (mobi[i] - 1);
		if (mobi[i] == 1) { mobi_ilist.push_back(i); }
		else if (mobi[i] == -1) { mobi_ilist.push_back(-i); }
		for (int j = 2; j <= n / i; j++) {
			mobi[i * j] = (mobi[i * j] - mobi[i]);
		}
	}

	hashed_res_me = 0;
	for (int i = 1; i <= n; i++) {
		for (auto mobis : mobi_ilist)
		{
			int j = mobis < 0 ? -mobis : mobis;
			if (j > n / i)break;
			if (mobis < 0) {
				fibo[i * j] = (fibo[i * j] + fibo[i]) % mod;
			}
			else {
				fibo[i * j] = (fibo[i * j] + mod - fibo[i]) % mod;
			}
		}
		res_me[i] = fibo[i];
		hashed_res_me ^= res_me[i];
	}
}

void process_fast() {
	lld fibo[2] = { 0,1 };
	for (int i = 1; i <= n; i++) {
		res_me[i] = 0;
	}
	hashed_res_me = 0;
	for (int i = 1; i <= n; i++) {
		lld ff = (fibo[1]+fibo[0])%mod;
		fibo[0] = fibo[1];
		fibo[1] = ff;
		ff = expp(fibo[0], m);
		for (int j = i; j <= n; j+=i) {
			res_me[j] = (res_me[j] + ff) % mod;
		}
		//printf("%lld, %lld\n", ff, res_me[i]);
		hashed_res_me ^= res_me[i];
	}
}

lld res_you[1000009];
lld hashed_res_you;
void process_naive() {
	lld res = 0;
	fibo[0] = 0;
	fibo[1] = 1;
	for (int i = 2; i <= n; i++) {
		fibo[i] = (fibo[i - 1] + fibo[i - 2]) % mod;
	}
	for (int i = 1; i <= n; i++) {
		fibo[i] = expp(fibo[i], m);
		res_you[i] = 0;
	}
	hashed_res_you = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= i / j; j++) {
			if (i % j == 0) {
				res_you[i] = (res_you[i] + fibo[j]) % mod;
				if (j * j != i) {
					res_you[i] = (res_you[i] + fibo[i / j]) % mod;
				}
			}
		}
		hashed_res_you ^= res_you[i];
	}
}
void process_wrong() {
	lld res = 0;
	fibo[0] = 0;
	fibo[1] = 1;
	for (int i = 2; i <= n; i++) {
		fibo[i] = (fibo[i - 1] + fibo[i - 2]) % mod;
	}
	for (int i = 1; i <= n; i++) {
		fibo[i] = expp(fibo[i], m);
		res_you[i] = 0;
	}
	hashed_res_you = 0;
	for (int i = 1; i <= n; i++) {
		lld cur = (fibo[i] * (n / i)) % mod;
		hashed_res_you ^= cur;
	}
}
int main() {
	scanf("%lld %lld", &n, &m);
	process_fast();
	printf("%lld\n", hashed_res_me);
}