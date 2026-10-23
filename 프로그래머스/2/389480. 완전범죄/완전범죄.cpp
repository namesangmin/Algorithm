#include <string>
#include <vector>
#include <algorithm>
#include <iostream>

#define INF 101010101
using namespace std;
vector<vector<vector<int>>> dp;
vector<vector<int>> infoV;
int N,M;

int func(int idx, int sumA, int sumB){
    if(sumA >= N || sumB >= M) return INF;
    if(idx >= infoV.size()) return sumA;
    
    
    if(dp[idx][sumA][sumB] != -1) return dp[idx][sumA][sumB];
    
    int goA = func(idx + 1, sumA + infoV[idx][0], sumB);
    int goB = func(idx + 1, sumA, sumB + infoV[idx][1]);
    
    return dp[idx][sumA][sumB] = min(goA, goB);
}

int solution(vector<vector<int>> info, int n, int m) {
    int answer = 0;
    infoV = info;
    N = n; M = m;
    dp.resize(info.size(), vector<vector<int>>(n, vector<int>(m,-1)));
    answer = func(0,0,0);
    
    if(answer == INF) answer = -1;
    
    return answer;
}