#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
int r, c, k;
vector<vector<int>> arr;

void input() {
	cin >> r >> c >> k;
	
	arr.resize(3, vector<int>(3,0));
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			cin >> arr[i][j];
		}
	}
}

bool cmp(const pair<int, int>& a, const pair<int, int>& b) {
	if (a.second != b.second) return a.second < b.second;  // 횟수 오름차순
	return a.first < b.first;                              // 같으면 수 오름차순
}

void count_sort(bool& prevE) {
	// 연산으로 비교를 해야 함
	// 읽는 방향을 다르게 함
	int curRow = prevE ? arr.size() : arr[0].size();
	int curCol = prevE ? arr[0].size() : arr.size();
	
	bool curE = (curRow >= curCol);
	bool read = (prevE == curE);

	int row, col;

	if (read) {
		row = arr.size();
		col = arr[0].size();
	}
	else {
		row = arr[0].size();
		col = arr.size();
	}

	vector<vector<int>> tmV_2D;
	int maxSize = 0;

	for (int r = 0; r < row; r++) {
		vector<pair<int,int>> memo;
		for (int i = 1; i <= 100; i++) {
			memo.push_back({ i,0 });
		}

		for (int c = 0; c < col; c++) {
			int curVal = read ? arr[r][c] : arr[c][r];
			if (curVal == 0) continue;
			memo[curVal - 1].second++;
		}

		// 정렬
		sort(memo.begin(), memo.end(), cmp);
		
		// 유효 숫자 담기
		vector<int> tmV;
		int cnt = 0;
		for (int i = 0; i < memo.size(); i++) {
			if (memo[i].second == 0) continue;
			int idx = memo[i].first;
			int val = memo[i].second;

			if (cnt >= 100) break;
			tmV.push_back(idx);
			tmV.push_back(val);
			cnt += 2;
		}

		// 쓰기
		if (tmV.size() > maxSize) maxSize = tmV.size();
		tmV_2D.push_back(tmV);
	}

	// 0 채우기
	for (int i = 0; i < tmV_2D.size(); i++) {
		tmV_2D[i].resize(maxSize, 0);
	}

	prevE = curE;
	arr = tmV_2D;
}

int func() {
	int ans = 0;
	bool prevE = true;

	while (true) {
		if (ans > 100) return -1;
		int row = prevE ? r - 1 : c - 1;
		int col = prevE ? c - 1 : r - 1;
		if (arr.size() > row && arr[0].size() > col && arr[row][col] == k)
			break;

		count_sort(prevE);
		ans++;
	}
	return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
	input();
	cout << func() << "\n";
	return 0;
}