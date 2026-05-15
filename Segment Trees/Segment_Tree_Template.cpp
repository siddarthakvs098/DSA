#include <bits/stdc++.h>
using namespace std;

#define int long long 

struct node{
    int sum;
    node(){
        sum =0;
    }
};


int arr[200200];
struct node T[800800];

node merge(struct node a, struct node b ){
    struct node c;
    c.sum = a.sum + b.sum ;
    return c;
}

void build(int node, int start, int end){

    if(start == end){
        T[node].sum = 0;
        return;
    }

    int mid = (start+end)/2;

    build(node*2, start, mid);
    build(node*2+1,mid+1,end);

    T[node] = merge(T[node*2],T[node*2+1]);
}

void update(int node, int start, int end, int i, int x){
    if(i< start or i > end){
        return;
    }

    if(start == end ){
        T[node].sum += x;
        return;
    }

    int mid = (start+end)/2;
    update(2*node, start, mid, i, x);
    update(2*node+1, mid+1, end, i, x);

    T[node] = merge(T[node*2],T[node*2+1]);

}

node query(int node, int start, int end , int l, int r){

    if( end < l or start > r){
        struct node n;
        return n;
    }

    if( l <= start and end <= r){
        return T[node];
    }
    int mid = (start+end)/2;
    return merge(query(node*2, start, mid, l, r), query(node*2+1,mid+1,end, l, r));

}


signed main(){

    int n,q;
    cin >> n >> q;
    for(int i=1;i<=n;i++){
        cin >> arr[i];  
    }

    build(1, 1, n);
    while(q--){
        int type,l,r,x,k;
        cin >> type;
        if(type == 1){
            cin >> l >> r >> x;
            update(1, 1, n, l, x);
            update(1, 1, n, r+1, -x);
        }
        else{
            cin >> k ;
            cout << query(1, 1, n, 1, k).sum+arr[k] << endl;
        }
    }
    return 0;
}