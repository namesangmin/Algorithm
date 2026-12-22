#include <iostream>
#include <vector>
#include <queue>

using namespace std;
vector<int> dura, robotLocate;
queue<int> robot;
int N, K;

void input() {
	cin >> N >> K;
	dura.resize(2 * N, 0);
	robotLocate.resize(2 * N, -1);

	for (int i = 0; i < 2 * N; i++) {
		cin >> dura[i];
	}
}
void rotate(int& up, int& down) {
	// 증가만 하면 됨
	// 벨트 이동
	up = (up - 1 + 2 * N) % (2 * N);
	down = (down - 1 + 2 * N) % (2 * N);
	
	// 벨트가 이동했을 때 로봇의 위치
	robotLocate[down] = -1;

	// 로봇 이동
	queue<int> tmQ;
	while (!robot.empty()) {
		int cR = robot.front();
		robot.pop();

		if (cR == down) continue;

		int nR = (cR + 1) % (2 * N);
		if (dura[nR] > 0 && robotLocate[nR] == -1) {
			int tm = robotLocate[cR];
			robotLocate[cR] = -1;
			robotLocate[nR] = tm;
			dura[nR]--;

			if (nR == down) {
				robotLocate[nR] = -1;
				continue;
			}
			tmQ.push(nR);
		}
		else {
			tmQ.push(cR);
		}
	}

	robot = tmQ;
}

void put(const int& up, const int& down, int& idx) {
	if (robotLocate[up] == -1 && dura[up] > 0) {
		robotLocate[up] = idx++;
		dura[up]--;
		robot.push(up);
	}
}

bool check() {
	int cnt = 0;
	for (int i = 0; i < 2 * N; i++) {
		if (dura[i] == 0) cnt++;
		if (cnt >= K) {
			return false;
		}
	}
	return true;
}

int func() {
	int ans = 0;
	// 공식 ((arr[i] - 1 + 2*N) % 2*N)
	
	int up = 0, down = N - 1;
	int idx = 0;
	int cnt = 0;
	while (true) {
		ans++;

		// 1. 벨트 -> 로봇 이동
		rotate(up, down);

		// 3. 올리기 & 내리기
		put(up, down, idx);

		// 4. 확인
		if (!check()) break;
	}

	return ans;
}

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	input();
	cout << func() << "\n";
	return 0;
}