#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<vector<int>> inputMap;
int  N;

// 배열을 아예 넘겨버려?
// 1. 먼저 방향이 있음.
// 2. 그 방향의 반대쪽부터 시작을 함
// 3. 첫 번째가 다음 걸 더해서 임시의 map에 저장
// 4. 끝까지 갔으면 이동할 차례
// 5. 이동도 마찬가지도 가던 방향의 반대쪽에서 시작
// 6. 모두다 이동을 했으면 맵을 다음 재귀로 넘김
static vector<vector<int>> _dirDown(vector<vector<int>> tmMap);
static vector<vector<int>> _dirUp(vector<vector<int>> tmMap);
static vector<vector<int>> _dirLeft(vector<vector<int>> tmMap);
static vector<vector<int>> _dirRight(vector<vector<int>> tmMap);
static vector<vector<int>>(*_fp[4])(vector<vector<int>> tmMap) = {_dirDown, _dirUp, _dirLeft, _dirRight};

void input() {
	cin >> N;

	inputMap.resize(N + 1, vector<int>(N + 1, 0));
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			cin >> inputMap[i][j];
		}
	}
}

// 도형들이 아래로 이동
static vector<vector<int>> _dirDown(vector<vector<int>> tmMap) {
	int tmMapSize = tmMap.size();

	vector<vector<int>> returnMap;
	returnMap.resize(N + 1, vector<int>(N + 1, 0));

	for (int j = tmMapSize - 1; j >= 0; j--) {
		int prevNum = 0;
		int prevRow = tmMapSize - 1;

		for (int i = tmMapSize - 1; i >= 0; i--) {
			// 값이 같을 떄 -> 더함
			if (prevNum != 0 && prevNum == tmMap[i][j]) {
				returnMap[prevRow][j] = prevNum + tmMap[prevRow][j];
				prevNum = 0;
				continue;
			}
			// 값이 다를 때 -> 더하지 않고 각각 위치에 값을 저장
			else if (prevNum != 0 && prevNum != tmMap[i][j]) {
				returnMap[prevRow][j] = prevNum;
			}

			if (tmMap[i][j] != 0) {
				prevNum = tmMap[i][j];
				prevRow = i;
			}
		}

		if (prevNum != 0) {
			returnMap[prevRow][j] = prevNum;
		}
	}

	// 2. 이동
	// 열
	for (int j = tmMapSize - 1; j >= 0; j--) {
		int prevRow = tmMapSize - 1;

		// 행
		for (int i = tmMapSize - 1; i >= 0; i--) {
			if (returnMap[i][j] != 0) {
				int tm = returnMap[i][j];
				returnMap[i][j] = 0;
				returnMap[prevRow][j] = tm;
				prevRow--;
			}
		}
	}
	return returnMap;
}

// 도형들이 위로 이동
static vector<vector<int>> _dirUp(vector<vector<int>> tmMap) {
	int tmMapSize = tmMap.size();

	vector<vector<int>> returnMap;
	returnMap.resize(N + 1, vector<int>(N + 1, 0));

	// 열
	for (int j = 0; j < tmMapSize; j++) {
		int prevNum = 0;
		int prevRow = 0;
		
		// 행
		for (int i = 0; i < tmMapSize; i++) {
			// 값이 같을 떄 -> 더함
			if (prevNum != 0 && prevNum == tmMap[i][j]) {
				returnMap[prevRow][j] = prevNum + tmMap[prevRow][j];
				prevNum = 0;
				continue;
			}
			// 값이 다를 때 -> 더하지 않고 각각 위치에 값을 저장
			else if (prevNum != 0 && prevNum != tmMap[i][j]) {
				returnMap[prevRow][j] = prevNum;
			}

			if (tmMap[i][j] != 0) {
				prevNum = tmMap[i][j];
				prevRow = i;
			}
		}

		if (prevNum != 0) {
			returnMap[prevRow][j] = prevNum;
		}
	}

	// 2. 이동
	// 열
	for (int j = 0; j < tmMapSize; j++) {
		int prevRow = 0;
		
		// 행
		for (int i = 0; i < tmMapSize; i++) {
			if (returnMap[i][j] != 0) {
				int tm = returnMap[i][j];
				returnMap[i][j] = 0;
				returnMap[prevRow][j] = tm;
				prevRow++;
			}
		}
	}

	return returnMap;
}

// 도형들이 오른쪽으로 이동
static vector<vector<int>> _dirRight(vector<vector<int>> tmMap) {
	int tmMapSize = tmMap.size();

	vector<vector<int>> returnMap;
	returnMap.resize(N + 1, vector<int>(N + 1, 0));

	for (int i = tmMapSize - 1; i >= 0; i--) {
		int prevNum = 0;
		int prevCol = tmMapSize - 1;

		for (int j = tmMapSize - 1; j >= 0; j--) {
			// 값이 같을 떄 -> 더함
			if (prevNum != 0 && prevNum == tmMap[i][j]) {
				returnMap[i][prevCol] = prevNum + tmMap[i][prevCol];
				prevNum = 0;
				continue;
			}
			// 값이 다를 때 -> 더하지 않고 각각 위치에 값을 저장
			else if (prevNum != 0 && prevNum != tmMap[i][j]) {
				returnMap[i][prevCol] = prevNum;
				// returnMap[i][j] = tmMap[i][j]; -> 아직 적으면 안됨. 해당 숫자로 다시 봐야함
			}

			if (tmMap[i][j] != 0) {
				prevNum = tmMap[i][j];
				prevCol = j;
			}
		}

		if (prevNum != 0) {
			returnMap[i][prevCol] = prevNum;
		}
	}

	// 2. 이동
	for (int i = tmMapSize - 1; i >= 0; i--) {
		int prevCol = tmMapSize - 1;
		for (int j = tmMapSize - 1; j >=0; j--) {
			if (returnMap[i][j] != 0) {
				int tm = returnMap[i][j];
				returnMap[i][j] = 0;
				returnMap[i][prevCol] = tm;
				prevCol--;
			}

		}
	}

	return returnMap;
}

// 도형들이 왼쪽으로 이동
static vector<vector<int>> _dirLeft(vector<vector<int>> tmMap) {
	int tmMapSize = tmMap.size();

	vector<vector<int>> returnMap;
	returnMap.resize(N + 1, vector<int>(N + 1, 0));

	// 1. 더하기
	for (int i = 0; i < tmMapSize; i++) {
		int prevNum = 0;
		int prevCol = 0;
		for (int j = 0; j < tmMapSize; j++) {
			// 값이 같을 떄 -> 더함
			if (prevNum != 0 && prevNum == tmMap[i][j]) {
				returnMap[i][prevCol] = prevNum + tmMap[i][prevCol];
				prevNum = 0;
				continue;
			} 
			// 값이 다를 때 -> 더하지 않고 각각 위치에 값을 저장
			else if (prevNum != 0 && prevNum != tmMap[i][j]) {
				returnMap[i][prevCol] = prevNum;
				// returnMap[i][j] = tmMap[i][j]; -> 아직 적으면 안됨. 해당 숫자로 다시 봐야함
			}
			
			if (tmMap[i][j] != 0) {
				prevNum = tmMap[i][j];
				prevCol = j;
			}
		}

		if (prevNum != 0) {
			returnMap[i][prevCol] = prevNum;
		}
	}

	// 2. 이동
	for (int i = 0; i < tmMapSize; i++) {
		int prevCol = 0;
		for (int j = 0; j < tmMapSize; j++) {
			if (returnMap[i][j] != 0) {
				int tm = returnMap[i][j];
				returnMap[i][j] = 0;
				returnMap[i][prevCol] = tm;
				prevCol++;
			}

		}
	}

	return returnMap;
}

static int _move(vector<vector<int>> tmMap, int cnt) {
	if (cnt >= 5) {
		int tmMapSize = tmMap.size();
		int tmMax = 0;
		for (int i = 0; i < tmMapSize; i++) {
			for (int j = 0; j < tmMapSize; j++) {
				if (tmMap[i][j] > tmMax) {
					tmMax = tmMap[i][j];
				}
			}
		}
		return tmMax;
	}

	// 배열을 아예 넘겨버려?
	// 1. 먼저 방향이 있음.
	// 2. 그 방향의 반대쪽부터 시작을 함
	// 3. 첫 번째가 다음 걸 더해서 임시의 map에 저장
	// 4. 끝까지 갔으면 이동할 차례
	// 5. 이동도 마찬가지도 가던 방향의 반대쪽에서 시작
	// 6. 모두다 이동을 했으면 맵을 다음 재귀로 넘김
	
	// 방향
	int returnAns = 0;
	for (int d = 0; d < 4; d++) {
		vector<vector<int>> tmVec = _fp[d](tmMap);
		returnAns = max(returnAns, _move(tmVec, cnt + 1));
	}

	// 만약 tmAns가 func에 선언되어 있고, 
	// _move가 int형으로 최댓값을 구해서 리턴을 하는 재귀였으면 음.. 어떻게 해야되지
	return returnAns;
}

void func() {	
	cout << _move(inputMap, 0) << "\n";
}

int main() {
	input();
	func();
	return 0;
}