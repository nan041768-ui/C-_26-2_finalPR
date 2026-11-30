#include <iostream>
#include <random>
#include <string>
using namespace std;

class Seed {
public:
    unsigned int seed; // 음수 안나오게

    void set_seed(string name, string date) {

        seed = 0;

        // 이름을 숫자로 바꿔서 더함 ( 같은 사람이 같은 날에 운세를 보면 같은 값이 나오게 하려고 )
        for (int i = 0; i < static_cast<int>(name.length()); i++) {
            seed = seed + static_cast<unsigned char>(name[i]);
        }

        // 날짜도 숫자로 바꿔서 더함 ( 이하 동문 )
        for (int i = 0; i < static_cast<int>(date.length()); i++) {
            seed = seed + static_cast<unsigned char>(date[i]);
        }
    }
};

class User {
public:
    string name;   // 이름
    string date;   // 오늘 날짜 (예: 20261127 또는 1127)
    string ans[3]; // O/X 답변 3개
};



class Cal : public Seed {
public:
    void show_fortune(string name) {
        mt19937 get(seed);
        int luck = get() % 5; // 멘트 더 추가해도 됨

        string text[5] = {
           "대길: 뭘 해도 되는 날!!!",
           "길: 기분 좋은 하루!",
           "보통: 무난하고 차분한 하루",
           "주의: 뭔가 안되는 날..",
           "최악: 뭘 해도 안되는 날... 조심 또 조심!!!" };

        cout << endl
            << "[" << name << "님의 운세] " << text[luck] << endl;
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
    "사교적이고 에너지 넘치는 리더",   // X O X
    "다정하게 분위기를 만드는 중재자", // X O O
    "꼼꼼하고 책임감 강한 계획가",     // O X X
    "냉철하고 논리적인 분석가",        // O X O
    "열정적이고 추진력 있는 도전가",   // O O X
    "섬세하고 배려 깊은 조율가" };      // O O O



// ---------행운 아이템 - colors[5], foods[5]-------
string colors[5] = { "포레스트 그린", "스카이 블루", "코랄 핑크", "레몬 옐로우", "라벤더 퍼플" };
string foods[5] = { "달콤한 마카롱", "따뜻한 라떼", "매콤한 떡볶이", "바삭한 치킨", "시원한 아이스크림" };


// 첫 메뉴 출력
void start() {
    cout << "\n\n========================================" << endl;
    cout << "            랜덤 운명 연구소  " << endl;
    cout << "========================================\n\n";
    cout << "1. O/X 운명 분석 및 오늘의 운세 보기" << endl;
    cout << "0. 종료" << endl;
    cout << "----------------------------------------" << endl;
}

// -------O/X 입력될 때까지 반복해서 입력받는 함수 getOX()------------
string getOX() {
    string ans;

    while (true) {

        cout << ">> 답변 입력 (O 또는 X): ";
        cin >> ans;

        if (ans == "O" || ans == "o") {
            return "O";
        }
        else if (ans == "X" || ans == "x")
        {
            return "X";
        }
        else
        {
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

        }
        else {
            stars += "☆";
        }
    }
    return stars;
}



// ---------별 개수 → (설명)---------
string starTxt(int count) {

    if (count <= 2) {
        return "(주의)";
    }

    else if (count == 3) {
        return "(보통)";
    }

    else {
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
void prtResult(User u, unsigned int seed) {

    int typeIndex = getTypeIndex(u);

    mt19937 get(seed);
    int study = static_cast<int>(get() % 5) + 1;     // 1 ~ 5
    int money = static_cast<int>(get() % 5) + 1;     // 1 ~ 5
    int colorIdx = static_cast<int>(get() % 5);      // 0 ~ 4
    int foodIdx = static_cast<int>(get() % 5);       // 0 ~ 4
    int luckyNum = static_cast<int>(get() % 99) + 1; // 1 ~ 99

    cout << "\n|----------------------------------------|\n";
    cout << "|             [ 분석 결과 ]              |\n";
    cout << "|----------------------------------------|\n";
    cout << "|\033[42G|\n";
    cout << "|      이름: " << u.name << " 님\033[42G|\n";
    cout << "|      오늘 날짜: " << u.date << "\033[42G|\n";
    cout << "|\033[42G|\n";

    cout << "|    ▶ [당신의 성향 유형은?]\033[42G|\n";
    cout << "|    \"" << types[typeIndex] << "\"\033[42G|\n";
    cout << "|\033[42G|\n";

    cout << "|    ▶ [오늘의 운세는?]\033[42G|\n";
    cout << "|      학업운: " << mkStar(study) << " " << starTxt(study) << "\033[42G|\n";
    cout << "|      금전운: " << mkStar(money) << " " << starTxt(money) << "\033[42G|\n";
    cout << "|\033[42G|\n";

    cout << "|    ▶ [오늘의 행운 아이템!]\033[42G|\n";
    cout << "|      색상: " << colors[colorIdx] << "\033[42G|\n";
    cout << "|      숫자: " << luckyNum << "\033[42G|\n";
    cout << "|      음식: " << foods[foodIdx] << "\033[42G|\n";
    cout << "|\033[42G|\n";
    cout << "|========================================|\n\n";
}

int main() {

    int menu = -1;

    while (menu != 0)
    {
        start();
        cout << "선택: ";
        cin >> menu;

        if (menu == 1)
        {
            User user;
            Cal fortune;

            cout << "\n========================================\n";
            cout << " 이름을 입력하세요 (띄어쓰기 없이): ";
            cin >> user.name;

            cout << " 오늘 날짜를 입력하세요 (예: 20261127): ";
            cin >> user.date;
            cout << "========================================\n";

            fortune.set_seed(user.name, user.date);
            fortune.show_fortune(user.name);

            for (int i = 0; i < 3; i++)
            {
                cout << "\n[Q" << i + 1 << "] " << quests[i] << "\n";
                user.ans[i] = getOX();
            }

            prtResult(user, fortune.seed);
        }
        else if (menu == 0)
        {
            cout << "\n—— 실행 종료. 좋은 하루 보내세요! ——\n\n";
        }
        else
        {
            cout << "\n—— ✘ 1 또는 0만 입력해주세요 ✘ ——\n\n";
        }
    }

    return 0;
}
