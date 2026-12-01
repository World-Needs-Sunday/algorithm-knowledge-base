#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
const int INF = 0x3f3f3f3f;
struct edge
{
	int p,q,t;
	edge(){}
	edge(int a,int b,int c)
	{
		p = a;
		q = b;
		t = c;
	}
};
struct cmp
{
	bool operator() (edge& a,edge& b)
	{
		return a.t < b.t;
	}
};

vector<edge> edges;
vector<int> sum,A,fa,w,ans;
void init(int n,int m)
{
	edges.assign(m,{});
	sum.assign(1 << n,INF);
	A.assign(n,0);
	fa.assign(n,0);
	w.assign(1 << n,INF);
	ans.assign(1 << n,INF);
}

int find_fa(int rt)
{
	if(rt != fa[rt]) fa[rt] = find_fa(fa[rt]);
	return fa[rt];
}

int fn_count(unsigned int mask)
{
	int cost = 0;
	while(mask)
	{
		cost += 1;
		mask &= (mask - 1);
	}
	return cost;
}

int fn(unsigned int mask,int n,int m)
{
	for(int i = 0;i < n;i++) fa[i] = i;
	int cnt = 0,ans = 0;
	int max_cnt = fn_count(mask) - 1;
	if(max_cnt <= 0) return 0;
	for(int i = 0;i < m;i++)
	{
		int p = edges[i].p;
		int q = edges[i].q;
		if(!((mask >> p) & 1) || !((mask >> q) & 1)) continue;
		
		int fa_p = find_fa(p);
		int fa_q = find_fa(q);
		if(fa_p == fa_q) continue;
		
		fa[fa_q] = fa_p;
		++cnt;
		ans += edges[i].t;
		
		if(cnt == max_cnt) return ans;
	}
	return INF;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);cout.tie(nullptr);
	int N,M;
	cin >> N >> M;
	init(N,M);
	for(int i = 0;i < N;i++) cin >> A[i];
	for(int i = 0;i < M;i++) cin >> edges[i].p >> edges[i].q >> edges[i].t;
	sort(edges.begin(),edges.end(),cmp());
	sum[0] = 0;
	for(unsigned int i = 0;i < (unsigned int)1 << N;i++)
	{
		unsigned int k = i & -i;
		if(k != 0) sum[i] = sum[i ^ k] + A[__builtin_ctz(k)];
		w[i] = fn(i,N,M);
	}
	
	ans[0] = 0;
	for(unsigned int i = 0;i < (unsigned int)1 << N;i++)
	{
		for(unsigned int j = i;j;j = (j - 1) & i)
		{
			if(sum[j] == 0) ans[i] = min(ans[i] , ans[i ^ j] + w[j]);
		}
	}
	
	if(ans[((unsigned int)1 << N) - 1] == INF) cout << "Impossible";
	else cout << ans[((unsigned int)1 << N) - 1];
	return 0;
}
