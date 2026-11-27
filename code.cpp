#include <iostream>
#include <string>
#include <cstdlib>   // srand(), rand() 
using namespace std;

class User {
public:
   string name;     // 이름
   int date;        // 오늘 날짜 (숫자 직접 입력, 예: 1127)
   string ans[3];   // O/X 답변 3개
};

class Cal : public User {
public:
   void random_seed() {
      int seed = name.length() * date; // 이름 길이 x 오늘 날짜
      srand(seed);                     // 계산 숫자 기준 난수 규칙 설정
   }
};

// ------질문 3개: string 배열----------
string quests[3] = {
   "나는 계획이 틀어지면 스트레스를 많이 받는다.",
   "처음 보는 사람에게 먼저 다가가 말을 거는 편이다.",
   "스트레스를 받으면 밖으로 나가기보단 혼자 쉬는 편이다." };

// 성향 유형 배열[8] (O=1, X=0 으로 계산한 번호)
string types[8] = {
   "느긋하고 자유로운 몽상가",        // X X X
   "호기심 많은 활발한 탐험가",       // X X O
   "사교적이고 에너지 넘치는 리더",    // X O X
   "다정하게 분위기를 만드는 중재자",   // X O O
   "꼼꼼하고 책임감 강한 계획가",      // O X X
   "냉철하고 논리적인 분석가",        // O X O
   "열정적이고 추진력 있는 도전가",    // O O X
   "섬세하고 배려 깊은 조율가"};      // O O O


// ---------행운 아이템 - colors[5], foods[5]-------
string colors[5] = {"포레스트 그린", "스카이 블루", "코랄 핑크", "레몬 옐로우", "라벤더 퍼플"};
string foods[5] = {"달콤한 마카롱", "따뜻한 라떼", "매콤한 떡볶이", "바삭한 치킨", "시원한 아이스크림"};


// ------------첫 메뉴 출력 prtMenu()----------
void prtMenu() {
   cout << "\n\n========================================\n";
   cout << "         ✨ 랜덤 운명 연구소 ✨\n";
   cout << "========================================\n\n";
   cout << "1. O/X 운명 분석 시작하기\n";
   cout << "2. 프로그램 종료\n";
}


// -------O/X 입력될 때까지 반복해서 입력받는 함수 getOX()------------
string getOX() {
   string ans; // ---o/x---

   while (true) {
      cout << ">> 답변 입력 (O 또는 X): ";
      cin >> ans;

      if (ans == "O" || ans == "o") {
         return "O";
      } else if (ans == "X" || ans == "x") {
         return "X";
      } else {
         cout << "O 또는 X만 입력해주세요!\n";
      }
   }
}

// ---------별점 문자열 함수 (ex. 3 → ★★★☆☆)-----------
string mkStar(int count) {
   string stars = "";

   for (int i = 0; i < 5; i++) {
      if (i < count) {
         stars += "★";
      }else {
         stars += "☆";
      }
   }
   return stars;
}

// ---------별 개수 → 설명---------
string starTxt(int count) {
   if (count <= 2) {
      return "(주의)";
   } else if (count == 3) {
      return "(보통)";
   } else {
      return "(좋음)";
   }
}

// 답변 → 성향 번호 계산
int getTypeIndex(User u) {
   int index = 0;

   for (int i = 0; i < 3; i++) {
      index = index * 2;
      if (u.ans[i] == "O") {
         index = index + 1;
      }
   }
   return index;
}

// --------분석 결과 출력--------
void prtResult (User u) {
   int typeIndex = getTypeIndex(u);

   // rand() 이용: 랜덤 숫자 출력
   int study = rand() % 5 + 1;      // 1 ~ 5
   int money = rand() % 5 + 1;      // 1 ~ 5
   int colorIdx = rand() % 5;       // 0 ~ 4
   int foodIdx = rand() % 5;        // 0 ~ 4
   int luckyNum = rand() % 99 + 1;  // 1 ~ 99

   cout << "\n|----------------------------------------|\n";
   cout << "|             [ 분석 결과 ]              |\n";
   cout << "|----------------------------------------|\n|\t\t\t\t\t |\n";
   cout << "|\t✤ 이름: " << u.name << " 님\t\t |\n";
   cout << "|\t✤ 오늘 날짜: " << u.date << "\t\t |\n|\t\t\t\t\t |\n";

   cout << "|\t▶ [당신의 성향 유형은?]\t\t |\n";
   cout << "|\t\"" << types[typeIndex] << "\"\t |\n|\t\t\t\t\t |\n";

   cout << "|\t▶ [오늘의 운세는?]\t\t |\n";
   cout << "|\t☘︎ 학업운: " << mkStar(study) << " " << starTxt(study) << "\t\t |\n";
   cout << "|\t☘︎ 금전운: " << mkStar(money) << " " << starTxt(money) << "\t\t |\n|\t\t\t\t\t |\n";

   cout << "|\t▶ [오늘의 행운 아이템!]\t\t |\n";
   cout << "|\t☘︎ 색상: " << colors[colorIdx] << "\t\t |\n";
   cout << "|\t☘︎ 숫자: " << luckyNum << "\t\t\t |\n";
   cout << "|\t☘︎ 음식: " << foods[foodIdx] << "\t\t |\n|\t\t\t\t\t |\n";
   cout << "|========================================|\n\n";
}

int main() {
   int menu = 0;

   while (true) {
      prtMenu();
      cout << "\n>> 메뉴를 선택하세요 (1~2): ";
      cin >> menu;

      if (menu == 1) {
         Cal user;

         cout << "\n========================================\n";
         cout << "☘︎ 이름을 입력하세요 (띄어쓰기 없이): ";
         cin >> user.name;

         cout << "☘︎ 오늘 날짜를 숫자로 입력하세요 (예: 1127): ";
         cin >> user.date;
         cout << "========================================\n";

         user.random_seed(); // 이름 길이 + 날짜 기준 난수 시작점 설정


         for (int i = 0; i < 3; i++) {
            cout << "\n[Q" << i + 1 << "] " << quests[i] << "\n";
            user.ans[i] = getOX();
         }

         prtResult(user);

      } else if (menu == 2) {
         cout << "\n☺︎ 종료되었습니다. 오늘도 좋은 하루 보내세요! ☺︎\n\n";
         break;
      }else {
         cout << "\n---- ✘ 1 또는 2만 입력해주세요 ✘ ----\n\n";
      }
   }

   return 0;
}