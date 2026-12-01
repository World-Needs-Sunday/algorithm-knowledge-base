#include<bits/stdc++.h>
using namespace std;
const int nmax_h = 8;
const int nmax_k = 100;
const int nmax_mask = 1 << nmax_h;
const int INF = 0x3f3f3f3f;
int dp[2][nmax_k + 5][nmax_mask][nmax_h + 1], a[nmax_k + 5];
int cnt_1(int num)
{
	int cnt = 0;
	while (num)
	{
		++cnt;
		num &= (num - 1);
	}
	return cnt;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr); cout.tie(nullptr);
	int n, k;
	int idx = 0;
	while (true)
	{
		++idx;
		cin >> n >> k;
		if (n == 0 && k == 0) break;
		int mask_ans = 0;
		memset(dp, 0x3f, sizeof(dp));
		for (int i = 0; i < n; i++)
		{
			cin >> a[i];
			a[i] -= 24;
			mask_ans |= (1 << (a[i] - 1));
		}

		int nmax_mask = 1 << nmax_h;
		int cur = 0, nxt = 1;
		for (int i = 1; i <= nmax_h; i++) dp[cur][0][0][i] = 1;
		for (int i = 0; i < n; i++)
		{
			memset(dp[nxt], 0x3f, sizeof(dp[nxt]));
			for (int mk = 0; mk <= k; mk++)
			{
				for (int mask = nmax_mask - 1; mask >= 0; mask--)
				{
					for (int tail = 1; tail <= nmax_h; tail++)
					{
						if (dp[cur][mk][mask][tail] == INF) continue;
						dp[nxt][mk][mask | (1 << (a[i] - 1))][a[i]] = min(dp[nxt][mk][mask | (1 << (a[i] - 1))][a[i]], dp[cur][mk][mask][tail] + (tail == a[i] ? 0 : 1));
						dp[nxt][mk + 1][mask][tail] = min(dp[nxt][mk + 1][mask][tail], dp[cur][mk][mask][tail]);
					}
				}
			}
			swap(cur, nxt);
		}

		int ans = INF;
		for (int mk = 0; mk <= k; mk++)
		{
			for (int mask = nmax_mask - 1; mask >= 0; mask--)
			{
				for (int tail = 1; tail <= nmax_h; tail++)
				{
					ans = min(ans, dp[cur][mk][mask][tail] + cnt_1((~mask) & mask_ans));
				}
			}
		}
		cout << "Case " << idx << ": " << ans << '\n' << '\n';
	}

	return 0;
}