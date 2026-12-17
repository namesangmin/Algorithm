#include <iostream>
#include <string>

using namespace std;

string arr[4];
int answer;

void _move(const int& idx, const int& dir) {
    int arrSize = arr[idx].size();
    char cur, prev;
    cur = arr[idx][0];
    for (int i = 1; i <= arrSize; i++) {
        prev = arr[idx][(arrSize + dir * i) % arrSize];
        arr[idx][(arrSize + dir * i) % arrSize] = cur;
        cur = prev;
    }
}

void func(const int& idx, const int& dir) {
    int dirs[4] = { 0, };
    dirs[idx] = dir;

    int nDir_l = dir, nDir_r = dir;
    int cIdx_l = idx, cIdx_r = idx;
    bool isT_l = true, isT_r = true;

    for (int i = 1; i <= 4; i++) {
        int nextIdx = idx + i;
        int prevIdx = idx - i;

        if (nextIdx < 4 && isT_r) {
            char nextIdx_l = arr[nextIdx][6];
            char curIdx_r = arr[cIdx_r][2];

            if (nextIdx_l != curIdx_r) {
                nDir_r = nDir_r >= 1 ? -1 : 1;
                dirs[nextIdx] = nDir_r;
            }
            else {
                isT_r = false;
            }
        }

        if (prevIdx >= 0 && isT_l) {
            char prevIdx_r = arr[prevIdx][2];
            char curIdx_l = arr[cIdx_l][6];

            if (prevIdx_r != curIdx_l) {
                nDir_l = nDir_l >= 1 ? -1 : 1;
                dirs[prevIdx] = nDir_l;
            }
            else {
                isT_l = false;
            }
        }

        cIdx_r = nextIdx;
        cIdx_l = prevIdx;
    }

    for (int i = 0; i < 4; i++) {
        if (dirs[i] != 0) {
            _move(i, dirs[i]);
        }
    }
}

void input() {
    for (int i = 0; i < 4; i++) {
        cin >> arr[i];
    }

    int K, idx, dir;
    cin >> K;
    for (int i = 0; i < K; i++) {
        cin >> idx >> dir;
        func(idx - 1, dir);
    }
}

int main() {
    input();
    int cnt = 1;
    for (int i = 0; i < 4; i++) {
        if (arr[i][0] == '1') {
            answer += cnt;
        }
        cnt *= 2;
    }
    cout << answer << "\n";
    return 0;
}