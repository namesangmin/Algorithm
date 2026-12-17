#include <iostream>
#include <vector>

using namespace std;

int N, M, i,j,k;
vector<int> arr;
int main(){
    cin >> N >> M;
    arr.resize(N+1,0);
    
    for(int p=0; p<M; p++){
        cin >> i >> j >> k;
        
        for(int q=i-1; q<j; q++){
            arr[q] = k;
        }
    }
    
    for(int p=0; p<N; p++){
        cout << arr[p] << " ";
    }
    
    return 0;
}