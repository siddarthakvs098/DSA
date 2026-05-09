#include <bits/stdc++.h>
using namespace std;

#define int long long 

int arr[200200];
int T[800800];


/*
CSES
Static Range Minimum Queries
*/


int min(int a, int b){
    if(a<b){
        return a;
    }
    return b;
}
void build (int node, int start, int end){
    if(start==end){
        T[node] = arr[start];
        return;
    }
    int mid = (start+end)/2;
    build(2*node, start, mid);
    build(2*node+1, mid+1, end);

    T[node] = min(T[2*node] , T[2*node+1]);
}

int update(int node, int start, int end, int i, int x){
    if( start == end){
        T[node] = x;
        return 1e18;
    }

    int mid = (start+end)/2;

    if(i<=mid){
        update(2*node, start, mid, i, x);
    }
    else{
        update(2*node+1, mid+1, end, i, x);
    }

    T[node] = min(T[2*node] , T[2*node+1]);
}

int query(int node, int start, int end, int l, int r){

    if( end < l or  start > r){
        return 1e18;
    }

    if( l <= start and end <= r){
        return T[node];
    }

    int mid = (start + end)/2;
    return min(query(2*node, start, mid, l, r) , query(2*node+1, mid+1, end, l, r));
}

signed main(){
    int n,q;
    cin >> n >> q;
    for(int i=1;i<=n;i++){
        cin >> arr[i];  
    }

    build(1, 1, n);

    while(q--){
        int l, r;
        cin>>l>>r;
        cout<<query(1, 1, n, l, r)<<endl;
    }
    return 0;

}