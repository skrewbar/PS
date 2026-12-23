---
name: commit-solution
description: 이 PS 저장소의 규칙에 맞춰 문제 풀이를 커밋한다. "커밋해줘", "푼 거 커밋", "풀이 올려줘", "commit this"처럼 BOJ, Codeforces, AtCoder, DOJ, Jungol 등의 풀이 파일을 커밋해 달라는 요청이면 플랫폼이나 문제 번호를 말하지 않았더라도 항상 사용한다. 설정, 스니펫 등 풀이가 아닌 변경만 커밋할 때는 사용하지 않는다.
---

# 문제 풀이 커밋

## 메시지 형식

제목 한 줄만 쓴다. 본문과 `Co-Authored-By` 같은 트레일러는 넣지 않는다.

| 경우 | 형식 |
| --- | --- |
| 문제 하나 | `🎈 Solve <OJ 이름> <번호>: <문제 이름>` |
| 한 대회의 여러 문제 | `🏆 Solve <대회> <문제 범위>` |
| 버추얼 참가로 푼 한 대회의 여러 문제 | `⏱️ Solve <대회> <문제 범위>` |

콜론은 뒤에 문제 이름이 올 때만 쓴다. 문제 범위 앞에는 쓰지 않는다.

문제 범위는 연속된 것끼리만 `-`로 묶고 나머지는 쉼표로 나눈다. A, B, C, D를 풀었으면 `A-D`, A, B, C, E를 풀었으면 `A-C, E`이다.

```
🎈 Solve BOJ 20670: 미스테리 싸인
🎈 Solve DOJ 664: fiXmArge
🎈 Solve Jungol 5515: 2xN 격자판에 1x1, 1x2, 1x3조각으로 타일 채우기
🎈 Solve Codeforces Round 1132 (Div. 2) C1: Disgusting + GCD (Constructive Version)
🎈 Solve AtCoder ABC 487 E: D//v//sible
🏆 Solve AtCoder ABC 489 A-E
🏆 Solve DOJ Beginner Contest 19 A-D, F
```

기존 커밋에는 다른 형식(`✅ ... 해결`, `AtCoder Beginner Contest 487: A-D` 등)도 섞여 있다. 기록과 이 문서가 다르면 이 문서를 따른다.

## 경로에서 OJ 이름과 번호 정하기

| 경로 | OJ 이름과 번호 |
| --- | --- |
| `BOJ/20670.cpp` | `BOJ 20670` |
| `DOJ/664.cpp` | `DOJ 664` |
| `DOJ/DOJ Beginner Contest 19/E.cpp` | `DOJ Beginner Contest 19 E` |
| `Jungol/5515.cpp` | `Jungol 5515` |
| `Codeforces/Round 1130 (Div. 2)/D.cpp` | `Codeforces Round 1130 (Div. 2) D` |
| `Codeforces/Edu Round 195 (Div. 2)/E.cpp` | `Educational Codeforces Round 195 (Rated for Div. 2) E` |
| `AtCoder/ABC 487/E.cpp` | `AtCoder ABC 487 E` |

이 표에 없는 경로나 구조라면 형식을 추측하지 말고 사용자에게 묻는다.

Codeforces 라운드 이름은 폴더 이름을 따른다. 공식 이름에 스폰서 등이 붙어 있어도(`DeepInfra Round 1 (Codeforces Round 1126, Div. 1 + Div. 2)`) `Codeforces Round 1126 (Div. 1 + Div. 2)`로 쓴다.

## 문제 제목 찾기

풀이 파일에는 제목이 없으므로 아래에서 조회한다. 기억이나 코드 내용으로 제목을 추측하지 않는다. 그럴듯하지만 틀린 제목은 나중에 알아채기 어렵다. 제목은 대소문자, 문장부호, `(Easy Version)` 같은 꼬리말까지 원문 그대로 쓰되 `&#39;`, `&amp;` 같은 HTML 엔티티는 원래 문자로 바꾼다.

**BOJ**: `<title>`이 `20670번: 미스테리 싸인` 형태다. solved.ac API는 봇 차단에 막힌다.

```bash
curl -sSL https://acmicpc.net/problem/20670 | grep -oE '<title>[^<]*'
```

**Jungol**: `<title>`에서 앞의 `5515번: `과 뒤의 ` - 정올 JUNGOL`을 뺀다.

```bash
curl -sSL https://jungol.co.kr/problem/5515 | grep -oE '<title>[^<]*'
```

**AtCoder**: 문제마다 글자와 제목이 한 줄씩 나온다.

```bash
curl -sS https://atcoder.jp/contests/abc487/tasks | grep -oE '<a href="/contests/abc487/tasks/[^"]*">[^<]*'
```

**Codeforces**: 라운드 번호와 contest ID는 다르므로 ID를 먼저 찾는다.

```bash
curl -sS 'https://codeforces.com/api/contest.list?gym=false' | jq -r '.result[] | select(.name | test("Round 1130\\b")) | "\(.id) \(.name)"'
curl -sS 'https://codeforces.com/api/problemset.problems' | jq -r '.result.problems[] | select(.contestId == 2272) | "\(.index): \(.name)"'
```

- 같은 번호의 Div. 1과 Div. 2는 ID가 다르다. 폴더 이름의 디비전과 맞는 쪽을 고른다.
- 두 디비전에 함께 나온 문제는 `problemset.problems`에 Div. 1 쪽으로만 실린다. Div. 2 목록에 찾는 글자가 없으면 `https://codeforces.com/api/contest.standings?contestId=<ID>`의 `.result.problems`를 본다. 이 API는 다른 매개변수를 붙이면 거부된다.

**DOJ**: 확인된 조회 방법이 없다. 대화에 제목이 나오지 않았다면 사용자에게 묻는다. 위의 조회가 실패했을 때도 마찬가지다.

`🏆`와 `⏱️` 커밋에는 제목이 들어가지 않으므로 조회하지 않아도 된다.

## 절차

이 문서에 정해지지 않은 경우를 만나면 기존 커밋을 보고 규칙을 유추하지 말고 사용자에게 묻는다.

1. `git -c core.quotepath=off status --short -uall`로 변경을 확인한다. `-uall`이 없으면 새 폴더 안의 파일이 보이지 않는다.
2. 새로 추가된 풀이를 커밋 단위로 나눈다.
   - 기본은 문제 하나에 커밋 하나다. 서로 다른 문제를 한 커밋에 섞지 않는다.
   - 같은 대회의 풀이 여러 개가 함께 남아 있으면 커밋 하나로 묶는다. 실제 참가(`🏆`)인지 버추얼 참가(`⏱️`)인지는 파일만 보고 알 수 없으므로, 대화에 나오지 않았다면 사용자에게 묻는다.
   - 그 대회의 문제를 나중에 하나 더 푼 것은 `🎈`이다.
   - 사용자가 특정 문제만 말했다면 그것만 커밋한다.
3. 커밋마다 경로를 지정한다. 이렇게 하면 이미 스테이징된 다른 변경이 섞이지 않는다. 폴더 이름에 공백과 괄호가 있으므로 따옴표로 감싸고, 제목에 `'`나 `$`가 있을 수 있으므로 메시지는 heredoc으로 넘긴다.

   ```bash
   git add -- "Codeforces/Round 1121 (Div. 2)/D.cpp"
   git commit -F - -- "Codeforces/Round 1121 (Div. 2)/D.cpp" <<'EOF'
   🎈 Solve Codeforces Round 1121 (Div. 2) D: Dr. Agos's Dark Mode
   EOF
   ```

4. `git log --stat`으로 방금 만든 커밋을 확인하고, 메시지와 남은 변경을 짧게 알린다.

커밋은 `main`에 바로 하고 푸시는 하지 않는다. 푸시는 사용자가 따로 요청할 때만 한다.

풀이 코드는 고치지 않는다. 이미 커밋된 풀이의 수정이나 설정 변경이 함께 있으면 `Solve` 커밋에 넣지 말고 남겨 둔 뒤 알린다.
