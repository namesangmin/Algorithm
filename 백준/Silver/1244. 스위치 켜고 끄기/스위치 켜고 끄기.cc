#include <iostream>
#include <vector>

using namespace std;
int N;
vector<int> arr;

void func(const int& a, const int& b) {
    if (a == 1) {

        for (int i = 1; i <= N; i++) {
            if (i % b == 0) {
                arr[i] = !arr[i];
            }
        }       
    }
    else {
        int l = b;
        int r = b;

        for (int i = 0; i <= N; i++) {
            if (l <= 0 || r > N) {
                if (l <= 0 && r > N) {
                    l++;
                    r--;
                }
                else if (l <= 0) {
                    l++;
                }
                else if (r > N) {
                    r--;
                }
                break;
            }

            if (arr[l] != arr[r]) break;

            if (l == r) {
                arr[l] = !arr[r];
            }
            else {
                arr[l] = !arr[l];
                arr[r] = !arr[r];
            }

            l--;
            r++;
        }
    }
}

void input() {
    cin >> N;
    arr.resize(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        cin >> arr[i];
    }

    int K, a, b;
    cin >> K;
    for (int i = 0; i < K; i++) {
        cin >> a >> b;
        func(a, b);
    }
}

int main() {
    input();

    for (int i = 1; i <= N; i++) {    
        cout << arr[i] << " ";
        if (i % 20 == 0) {
            cout << "\n";
        }
    }

    return 0;
}