# C++17 코딩테스트 STL 정리

2026-12-07 학습 노트. 대화에서 정리한 STL 설명과 코드 예제를 한 파일로 모았다. 각 코드 블록은 개별 예제이며 전체를 하나의 C++ 프로그램으로 합친 코드는 아니다.

## 1. vector — 크기, 공간, 인덱스

```cpp
vector<int> v;                // 빈 배열
vector<int> a(5);             // 0이 5개
vector<int> b(5, -1);         // -1이 5개
vector<vector<int>> grid(3, vector<int>(4, 0));
```

**reserve와 resize는 반드시 구분해야 한다.**

```cpp
vector<int> v;
v.reserve(100); // 저장 공간 확보. size는 여전히 0
v.push_back(7); // size = 1
v.resize(5);    // size = 5. 새로 늘어난 int 원소는 0
```

```cpp
vector<int> v;
v.reserve(100);
v[0] = 7; // 잘못된 접근! 실제 원소는 아직 없음
```

| 코드 | 의미 | 시간 복잡도 |
|---|---|---|
| v[i] | i번째 원소 | O(1) |
| v.push_back(x) | 끝에 추가 | 분할 상환 O(1) |
| v.pop_back() | 끝 원소 삭제 | O(1) |
| v.front(), v.back() | 처음·마지막 원소 | O(1) |
| v.size() | 원소 수 | O(1) |
| v.empty() | 비었는지 확인 | O(1) |
| v.insert(it, x) | 해당 위치 앞에 삽입 | O(n) |
| v.erase(it) | 해당 위치 삭제 | O(n) |
| v.clear() | 모든 원소 삭제 | O(n) |

front, back, pop_back은 **비어 있는 컨테이너에 사용하면 안 된다.**

size()는 부호 없는 정수 타입이다.

```cpp
// 빈 배열이면 size() - 1에서 언더플로가 발생할 수 있음
int right = v.size() - 1;

// 일반적인 코딩테스트 크기에서는 이렇게 사용
int right = static_cast<int>(v.size()) - 1;
```

## 2. 반복자 — begin은 첫 원소, end는 끝 다음

```cpp
vector<int> v = {10, 20, 30};
auto it = v.begin();
cout << *it;        // 10
cout << *(it + 1);  // 20
```

```text
값:       10  20  30  [끝 다음]
          ↑             ↑
        begin()        end()
```

**end()는 마지막 원소가 아니므로 역참조하면 안 된다.**

```cpp
auto it = find(v.begin(), v.end(), 20);
if (it != v.end()) {
    int value = *it;             // 20
    int index = it - v.begin();  // 1
}
```

반복자에 +1, 뺄셈을 할 수 있는지는 컨테이너에 따라 다르다.

```cpp
vector<int> v = {1, 2};
v.begin() + 1; // 지원

set<int> s = {1, 2};
// s.begin() + 1; // 지원하지 않음
```

set, map에서는 ++it, next(it) 등을 사용한다. distance(s.begin(), it)로 위치를 셀 수 있지만 O(n)이 걸릴 수 있다.

원소를 삭제하면서 반복할 때:

```cpp
for (auto it = v.begin(); it != v.end(); ) {
    if (*it == 20) {
        it = v.erase(it); // 다음 원소의 반복자 반환
    } else {
        ++it;
    }
}
```

vector는 재할당이 일어나면 기존 반복자·포인터·참조가 무효화된다. erase 후에는 삭제 위치부터 뒤쪽 반복자·참조도 무효화된다.

## 3. 범위 기반 반복문 — 복사와 참조

```cpp
for (auto x : v) {
    x++; // 복사본만 변경
}
for (auto& x : v) {
    x++; // 원본 변경
}
for (const auto& x : v) {
    cout << x; // 복사 없이 읽기
}
```

특히 문자열이나 2차원 배열에서 중요하다.

```cpp
for (auto row : grid) {
    // 행 전체를 매번 복사
}
for (const auto& row : grid) {
    // 행을 복사하지 않고 읽기
}
```

읽기만 하는 문자열·행·pair는 const auto&, 수정하려면 auto&를 우선 생각한다.

## 4. string — 검색·부분 문자열·삭제

```cpp
string s = "banana";
s.size();          // 6
s.substr(1, 3);    // "ana": 시작 인덱스, 길이
s.find("na");      // 2: 처음 일치하는 인덱스
s.find("na", 3);   // 4: 인덱스 3부터 검색
s.rfind("na");     // 4: 마지막으로 일치하는 위치
```

검색 실패는 string::npos다.

```cpp
auto pos = s.find("na");
if (pos != string::npos) {
    s.erase(pos, 2);
}
```

**substr와 인덱스 방식 erase의 두 번째 인자는 길이**다.

```cpp
s.substr(start, count);
s.erase(start, count);
```

반복자 구간은 끝을 제외한다.

```cpp
s.erase(s.begin() + 1, s.begin() + 3);
// 인덱스 1, 2 삭제
```

숫자 변환:

```cpp
int x = stoi("123");
long long y = stoll("123456789012");
string t = to_string(123);
int digit = '7' - '0'; // 7
char ch = 7 + '0';     // '7'
```

문자열 나누기:

```cpp
stringstream ss("apple banana orange");
string word;
while (ss >> word) {
    // 공백으로 나눈 단어
}
```

```cpp
stringstream ss("10:30");
string token;
while (getline(ss, token, ':')) {
    // "10", "30"
}
```

ss >> word는 공백을 건너뛰므로 **원래 공백 개수를 보존해야 하는 문제에는 맞지 않는다.**

### 실행 예제 — 주문 문자열 처리

아래 코드는 그대로 복사해 실행할 수 있다. `"apple,3,1200원"`에서 상품명·수량·가격을 분리하고 합계를 만든다.

```cpp
#include <iostream>
#include <string>
#include <sstream>
using namespace std;

int main() {
    string order = "apple,3,1200원";

    // 1. find: 쉼표의 인덱스 찾기
    auto pos = order.find(',');
    if (pos == string::npos) {
        cout << "잘못된 주문 형식\n";
        return 0;
    }

    // 2. substr: 처음부터 쉼표 직전까지 복사
    string product = order.substr(0, pos);
    cout << "상품: " << product << '\n';

    // 3. getline: 쉼표를 기준으로 문자열 분리
    stringstream ss(order);
    string name, quantityText, priceText;
    getline(ss, name, ',');         // "apple"
    getline(ss, quantityText, ','); // "3"
    getline(ss, priceText, ',');    // "1200원"

    // 4. find + erase: 가격에서 단위 삭제
    string unit = "원";
    auto unitPos = priceText.find(unit);
    if (unitPos != string::npos) {
        priceText.erase(unitPos, unit.size()); // "1200"
    }

    // 5. stoi: 문자열을 숫자로 바꾸어 계산
    int quantity = stoi(quantityText);
    int price = stoi(priceText);
    long long total = 1LL * quantity * price;

    // 6. to_string + 연결: 숫자를 다시 문자열로 변환
    string result = name + " " + to_string(quantity)
                  + "개, 합계 " + to_string(total) + "원";
    cout << result << '\n';

    // 7. push_back / pop_back: 마지막 문자 추가와 삭제
    result.push_back('!');
    cout << result << '\n';
    result.pop_back(); // result가 비어 있지 않은 상태에서 사용
    cout << result << '\n';

    return 0;
}
```

예상 출력:

```text
상품: apple
apple 3개, 합계 3600원
apple 3개, 합계 3600원!
apple 3개, 합계 3600원
```

- `find`는 반복자가 아니라 위치를 반환한다. 찾지 못하면 `string::npos`다.
- `substr(0, pos)`의 두 번째 인자는 끝 인덱스가 아니라 길이다. 여기서는 시작이 0이라 같은 숫자가 된다.
- `substr`는 복사한 문자열을 반환하고 원본은 유지한다. `erase`는 호출한 문자열 자체를 변경한다.
- `getline(ss, 변수, ',')`는 구분자인 쉼표를 소비하지만 결과 문자열에는 넣지 않는다.
- `string`의 인덱스와 길이는 바이트 단위다. UTF-8 한글 한 글자를 지울 때 길이 1을 가정하지 않고 `unit.size()`를 사용한다.
- 이 예제는 정해진 올바른 입력을 사용한다. 외부 입력을 처리한다면 필드 개수와 숫자 형식을 검사해야 한다. `stoi`는 숫자로 시작하는 문자열의 일부만 변환할 수도 있고, 변환 실패·범위 초과 시 예외가 발생할 수 있다.

연습: 주문을 `"banana,12,500원"`으로 바꾸면 합계가 `6000원`인지 확인한다.

## 5. sort — 비교자는 앞에 올 조건

```cpp
sort(v.begin(), v.end());              // 오름차순
sort(v.begin(), v.end(), greater<>()); // 내림차순
```

pair의 기본 정렬은 first 오름차순 → 같으면 second 오름차순이다.

```cpp
vector<pair<int, int>> songs = {
    {500, 0}, {600, 1}, {500, 2}
};
sort(songs.begin(), songs.end(),
     [](const auto& a, const auto& b) {
         if (a.first != b.first) {
             return a.first > b.first;
         }
         return a.second < b.second;
     });
// {600, 1}, {500, 0}, {500, 2}
```

**비교자에는 <=, >=를 쓰지 않는다.**

```cpp
return a.first >= b.first; // 잘못된 비교
```

같은 원소끼리 비교했을 때도 true가 되어 정렬 규칙을 위반한다.

greater<>()를 pair에 쓰면 first와 second 모두 내림차순이다. 베스트앨범처럼 방향이 다르면 직접 비교자를 작성해야 한다.

sort는 O(n log n)이고, vector·string·array처럼 임의 접근 반복자를 지원하는 대상에 사용할 수 있다. map, set에는 직접 사용할 수 없다.

## 6. map과 unordered_map — 키별 값 저장

```cpp
unordered_map<string, int> count;
count["kim"]++; // 없으면 0으로 만든 뒤 증가
count["kim"]++;
cout << count["kim"]; // 2
```

| 자료구조 | 키 순서 | 조회·삽입·삭제 |
|---|---|---|
| map | 기본적으로 오름차순 | O(log n) |
| unordered_map | 정렬되지 않음 | 평균 O(1), 최악 O(n) |

문자열 키는 해싱·비교에 문자열 길이에 따른 비용이 추가될 수 있다.

**존재 확인과 값 읽기를 구분해야 한다.**

```cpp
if (count.find("lee") != count.end()) {
    // 존재함
}
if (count["lee"] == 0) {
    // 없던 "lee"가 값 0으로 삽입될 수 있음
}
```

insert는 기존 값을 덮어쓰지 않는다.

```cpp
count.insert({"kim", 100}); // 이미 kim이 있으면 값 유지
count["kim"] = 100;        // 기존 값 덮어쓰기
```

순회:

```cpp
for (const auto& [name, value] : count) {
    cout << name << ' ' << value << '\n';
}
```

**값 기준으로 정렬**하려면 vector로 옮긴다.

```cpp
vector<pair<string, int>> items(count.begin(), count.end());
sort(items.begin(), items.end(),
     [](const auto& a, const auto& b) {
         if (a.second != b.second) return a.second > b.second;
         return a.first < b.first;
     });
```

## 7. set과 multiset — 중복과 정렬

```cpp
set<int> s;
s.insert(3);
s.insert(1);
s.insert(3);
// {1, 3}
```

- set: 중복 제거
- multiset: 중복 허용
- 둘 다 기본 오름차순 유지
- 주요 조회·삽입·삭제는 O(log n). 같은 값을 여러 개 삭제하면 삭제 개수에 따른 비용도 든다.

```cpp
multiset<int> ms = {1, 3, 3, 5};
ms.erase(3); // 값이 3인 원소를 전부 삭제
```

**하나만 삭제하려면 반복자로 삭제한다.**

```cpp
auto it = ms.find(3);
if (it != ms.end()) {
    ms.erase(it); // 한 개만 삭제
}
```

최솟값·최댓값:

```cpp
if (!s.empty()) {
    int smallest = *s.begin();
    int largest = *s.rbegin();
}
```

set<pair<int, int>>는 pair 전체를 비교한다.

```cpp
set<pair<int, int>> s = {{500, 0}, {500, 2}};
// 둘 다 저장
```

커스텀 비교자를 쓴다면 **비교자가 같은 것으로 판단한 원소가 중복으로 취급**된다. 재생 수만 비교하면 같은 재생 수의 서로 다른 곡을 잃을 수 있으니 인덱스까지 비교해야 한다.

## 8. stack, queue, deque

| 자료구조 | 용도 | 주요 함수 |
|---|---|---|
| stack | 최근 것부터 처리 | push, top, pop |
| queue | 먼저 들어온 것부터 처리 | push, front, pop |
| deque | 양 끝에서 넣고 빼기 | push_front/back, pop_front/back |

```cpp
queue<int> q;
q.push(10);
int cur = q.front();
q.pop();
```

**pop은 삭제만 하고 값을 반환하지 않는다.**

```cpp
int cur = q.pop(); // 안 됨
```

stack도 마찬가지다.

```cpp
int cur = st.top();
st.pop();
```

deque는 앞에서 삭제하는 비용이 O(1)이다. vector.erase(v.begin())는 뒤 원소를 옮겨야 해서 O(n)이다.

## 9. priority_queue — 최댓값·최솟값 먼저

기본은 최대 힙이다.

```cpp
priority_queue<int> maxHeap;
maxHeap.push(3);
maxHeap.push(8);
maxHeap.push(5);
cout << maxHeap.top(); // 8
```

최소 힙:

```cpp
priority_queue<int, vector<int>, greater<int>> minHeap;
```

다익스트라용:

```cpp
using ll = long long;
using State = pair<ll, int>; // {거리, 정점}
priority_queue<State, vector<State>, greater<State>> pq;
```

비어 있지 않을 때:

```cpp
auto [distance, node] = pq.top();
pq.pop();
```

| 연산 | 시간 복잡도 |
|---|---|
| top() | O(1) |
| push(), pop() | 일반적으로 O(log n) |

기본 vector 기반 힙에서 push는 재할당 시 O(n)이 들 수 있으며 분할 상환 관점에서 O(log n)으로 본다.

priority_queue는 **전체가 정렬된 배열이 아니다.** 가장 우선인 원소만 빠르게 꺼낼 수 있다. 임의 원소 검색·삭제나 일반적인 순회 기능은 제공하지 않는다.

## 10. lower_bound, upper_bound

**해당 비교 기준으로 정렬된 범위**에 사용한다.

```cpp
vector<int> v = {1, 2, 2, 2, 5};
auto lo = lower_bound(v.begin(), v.end(), 2);
auto hi = upper_bound(v.begin(), v.end(), 2);
cout << lo - v.begin(); // 1
cout << hi - v.begin(); // 4
cout << hi - lo;        // 3: 2의 개수
```

- lower_bound(x): **x 이상**인 첫 위치
- upper_bound(x): **x 초과**인 첫 위치

위 설명은 기본 오름차순 기준이다. 조건에 맞는 원소가 없으면 end()를 반환한다.

vector에서는 O(log n)이다. set, map에서는 **멤버 함수**를 사용해야 효율적이다.

```cpp
auto it = s.lower_bound(3); // O(log n)
```

```cpp
lower_bound(s.begin(), s.end(), 3);
// 비교 횟수는 로그 수준이지만 반복자 이동은 O(n)일 수 있음
```

## 11. 자주 쓰는 algorithm 함수

```cpp
reverse(v.begin(), v.end()); // 뒤집기

auto it = max_element(v.begin(), v.end());
auto jt = min_element(v.begin(), v.end());
```

최댓값과 인덱스:

```cpp
if (!v.empty()) {
    auto it = max_element(v.begin(), v.end());
    int value = *it;
    int index = it - v.begin();
}
```

max_element는 동률이면 **처음 나온 원소**의 반복자를 반환한다.

여러 값의 최댓값:

```cpp
int best = max({a, b, c, d});
```

중복 제거:

```cpp
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());
```

**unique는 연속 중복만 정리하고, 실제 크기는 줄이지 않는다.** 전체 중복을 없애려면 정렬과 erase를 함께 사용한다.

특정 값 전부 삭제:

```cpp
v.erase(remove(v.begin(), v.end(), 3), v.end());
```

조건에 맞는 원소 전부 삭제:

```cpp
v.erase(
    remove_if(v.begin(), v.end(),
              [](int x) { return x < 0; }),
    v.end()
);
```

개수와 조건 확인:

```cpp
count(v.begin(), v.end(), 3);

count_if(v.begin(), v.end(),
         [](int x) { return x % 2 == 0; });

all_of(v.begin(), v.end(),
       [](int x) { return x >= 0; });

any_of(v.begin(), v.end(),
       [](int x) { return x < 0; });
```

## 12. 합계·초기화·순열

accumulate는 **초기값 타입**이 중요하다.

```cpp
long long sum = accumulate(v.begin(), v.end(), 0LL);
```

```cpp
long long sum = accumulate(v.begin(), v.end(), 0);
// int로 누적하다 오버플로가 발생할 수 있음
```

초기화:

```cpp
fill(v.begin(), v.end(), -1);
iota(v.begin(), v.end(), 0); // 0, 1, 2, ...
```

memset은 바이트 단위로 채우므로 임의 정수 초기화에 쓰면 안 된다.

```cpp
int a[100];
fill(begin(a), end(a), 7); // 각 원소를 7로
// memset(a, 7, sizeof(a)); // 각 int를 7로 만드는 것이 아님
```

순열:

```cpp
sort(v.begin(), v.end());
do {
    // 현재 순열 사용
} while (next_permutation(v.begin(), v.end()));
```

모든 서로 다른 순열을 열거하려면 **오름차순에서 시작**한다. 순열 수는 빠르게 증가하므로 작은 입력에서만 사용한다.

## 직접 작성할 여섯 가지

읽고 끝내기보다 빈 파일에서 직접 작성한다.

1. vector의 특정 값 하나 삭제와 전부 삭제.
2. 문자열 검색 후 해당 부분 삭제.
3. 이름별 빈도를 세고, 빈도 내림차순·이름 오름차순으로 출력.
4. multiset에서 중복된 값 하나만 삭제.
5. {거리, 정점} 최소 힙 선언과 꺼내기.
6. 정렬된 배열에서 특정 값의 개수를 lower_bound, upper_bound로 구하기.

특히 **map/set의 중복 처리, 비교자의 동률 기준, 반복자와 인덱스 구분, long long 계산, 배열 경계**를 확실히 익힌다.

## 필요한 헤더

GCC 환경에서는 <bits/stdc++.h>를 쓰기도 하지만 표준 C++ 헤더는 아니다. 개별 표준 헤더를 사용한다면 다음을 참고한다.

```cpp
#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <sstream>
#include <algorithm>
#include <numeric>       // accumulate, iota
#include <map>
#include <unordered_map>
#include <set>
#include <stack>
#include <queue>         // queue, priority_queue
#include <deque>
#include <functional>    // greater
#include <iterator>      // next, distance, begin, end
#include <utility>       // pair
using namespace std;
```
