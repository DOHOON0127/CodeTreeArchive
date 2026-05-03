#include <iostream>
#include <queue>
#include <cstring>  

using namespace std;

int N, Q;
int board[20][20];
int newBoard[20][20];

int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};

bool isSplit(int id) {
    int sr = -1;
    int sc = -1;
    int total = 0;

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (board[r][c] == id) {
                total++;
                if (sr == -1) { // 처음 발견한 좌표
                    sr = r;
                    sc = c;
                }
            }
        }
    }

    if (total == 0) return false;

    bool visited[20][20] = {false, };
    queue<pair<int, int> > q;
    q.push(make_pair(sr, sc));
    visited[sr][sc] = true;
    int count = 1;

    while (!q.empty()) {
        int cr = q.front().first;
        int cc = q.front().second;
        q.pop();

        for (int d = 0; d < 4; d++) {
            int nr = cr + dr[d];
            int nc = cc + dc[d];

            if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
            if (visited[nr][nc]) continue;
            if (board[nr][nc] != id) continue;

            visited[nr][nc] = true;
            q.push(make_pair(nr, nc));
            count++;
        }
    }
    return count != total;
}

void moveToNew() {
    memset(newBoard, 0, sizeof(newBoard));

    while (true) {
        // 가장 넓은 무리 찾기
        int bestId = -1;
        int bestSize = 0;

        for (int id = 1; id <= Q; id++) {
            int size = 0;
            for (int r = 0; r < N; r++)
                for (int c = 0; c < N; c++)
                    if (board[r][c] == id) size++;

            if (size == 0) continue;

            if (size > bestSize) {
                bestSize = size;
                bestId = id;
            }
        }
        // 남은 무리 없으면 종료
        if (bestId == -1) break;

        // 이 무리의 좌상단 찾기
        int minR = N;
        int minC = N;

        for (int r = 0; r < N; r++)
            for (int c = 0; c < N; c++)
                if (board[r][c] == bestId) {
                    minR = min(minR, r);
                    minC = min(minC, c);
                }

        // 놓을 위치 탐색
        // x좌표(열) 작은 것 우선 → fc 먼저
        // y좌표 작은 것 우선 → 좌표평면 아래 → 배열에서 행 큰 것 → fr 큰 것부터
        bool placed = false;

        for (int fc = 0; fc < N && !placed; fc++) {
            for (int fr = N - 1; fr >= 0 && !placed; fr--) {

                // (fr, fc)에 놓을 수 있는지 체크
                bool canPlace = true;
                for (int r = 0; r < N && canPlace; r++) {
                    for (int c = 0; c < N && canPlace; c++) {
                        if (board[r][c] != bestId) continue;

                        // 원래 위치에서 minR, minC를 빼고 fr, fc를 더함
                        int nr = fr + (r - minR);
                        int nc = fc + (c - minC);

                        if (nr < 0 || nr >= N || nc < 0 || nc >= N)
                            canPlace = false;
                        else if (newBoard[nr][nc] != 0)
                            canPlace = false;
                    }
                }

                // 놓을 수 있으면 실제로 놓기
                if (canPlace) {
                    for (int r = 0; r < N; r++) {
                        for (int c = 0; c < N; c++) {
                            if (board[r][c] != bestId) continue;
                            int nr = fr + (r - minR);
                            int nc = fc + (c - minC);
                            newBoard[nr][nc] = bestId;
                        }
                    }
                    placed = true;
                }
            }
        }
        // board에서 이 무리 제거 (놓든 못 놓든)
        for (int r = 0; r < N; r++)
            for (int c = 0; c < N; c++)
                if (board[r][c] == bestId) board[r][c] = 0;
    }
    // 새 용기를 원본에 복사
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            board[r][c] = newBoard[r][c];
}

int getScore() {
    // 인접한 쌍 찾기
    bool adj[55][55] = {false};

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (board[r][c] == 0) continue;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d];
                int nc = c + dc[d];
                if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
                if (board[nr][nc] == 0) continue;
                if (board[r][c] == board[nr][nc]) continue;

                adj[board[r][c]][board[nr][nc]] = true;
                adj[board[nr][nc]][board[r][c]] = true;
            }
        }
    }

    // 인접한 쌍의 넓이 곱 합산
    int score = 0;
    for (int i = 1; i <= Q; i++) {
        for (int j = i + 1; j <= Q; j++) {
            if (!adj[i][j]) continue;

            // 각 무리의 넓이 세기
            int cnt1 = 0, cnt2 = 0;
            for (int r = 0; r < N; r++)
                for (int c = 0; c < N; c++) {
                    if (board[r][c] == i) cnt1++;
                    if (board[r][c] == j) cnt2++;
                }

            score += cnt1 * cnt2;
        }
    }
    return score;
}


int main () {
    cin >> N >> Q; // 배열 크기, 실험 횟수

    for (int i = 1; i <= Q; i++) { // 실험을 Q번 하는 중
        int x1, y_1, x2, y2;
        cin >> x1 >> y_1 >> x2 >> y2; // 2 2 5 6

        for (int r = N-y2; r <= N-y_1-1; r++) {
            for (int c = x1; c <= x2-1; c++) {
                // 원래 미생물이 있나? -> 잡아먹음
                board[r][c] = i;
            }
        }
        // 지금 영역이 다 채워진 상태

        // 원래 영역이 둘 이상으로 나눠 졌나? -> 이걸 어케하지? bfs이긴한데
        for (int j = 1; j < i; j++) {
            // 나눠짐?
            if (isSplit(j)) {
                for (int r = 0; r < N; r++) {
                    for (int c = 0; c < N; c++) {
                        if (board[r][c] == j) {
                            board[r][c] = 0;
                        }
                    }
                }
            }
        }
        // 이동하는 함수 (c작은애 먼저, r큰애 그다음)
        moveToNew();

        // 결과 출력하는 함수
        cout << getScore() << '\n';
    }

    return 0;
}