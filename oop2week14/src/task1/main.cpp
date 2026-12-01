// task1/main.cpp — 문제 1 [하] 시작 파일
// 빈 레코드 파일 만들기(슬라이드 43~44쪽) → 계좌번호 자리에 쓰기(46~49쪽) → 순서대로 읽기(53~55쪽)
// TODO 1~6을 채우세요. 이 파일은 그대로도 컴파일됩니다.
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

struct Client
{
    int account;         // 1~10, 0이면 빈 레코드
    char name[15];
    double balance;
};

const int SLOTS = 10;

// ClientData::setLastName과 같은 방식: 최대 14자만 복사하고 끝에 널 문자
void setName(Client& c, const string& s)
{
    size_t len = s.size() < 14 ? s.size() : 14;
    s.copy(c.name, len);
    c.name[len] = '\0';
}

int main()
{
    // ---- 1) 빈 레코드 10개로 credit.dat 만들기 ----
    {
        // TODO 1: credit.dat를 ios::out | ios::binary 로 여는 ofstream out을 만들고 실패를 검사하세요.
        // TODO 2: 빈 레코드 { 0, "", 0.0 } 을 SLOTS개 write 하세요.
        //         write의 첫 인자는 reinterpret_cast<const char*>(&blank), 둘째 인자는 sizeof(Client)입니다.
    }

    // TODO 3: credit.dat를 ios::in | ios::out | ios::binary 로 여는 fstream io를 만들고 실패를 검사하세요.

    // ---- 2) 입력받아 계좌번호 자리에 쓰기 ----
    cout << "Enter account (1 to 10), name, balance. Ctrl+Z to end.\n? ";
    int account = 0;
    string name;
    double balance = 0.0;
    int written = 0;
    // TODO 4: cin >> account >> name >> balance 가 성공하는 동안
    //         - 계좌번호가 1~10 밖이면 "Account must be 1 to 10." 을 출력하고 다시 묻습니다.
    //         - Client를 채우고(setName 사용) (account - 1) * sizeof(Client) 위치로 seekp 한 뒤 write 합니다.
    //         - written을 늘리고 "? "를 출력합니다.
    cout << '\n' << written << " records written\n\n";

    // ---- 3) 처음부터 읽으며 빈 레코드 건너뛰기 ----
    cout << fixed << setprecision(2);
    cout << left << setw(10) << "Account" << setw(16) << "Name"
         << right << setw(10) << "Balance" << '\n';
    int shown = 0;
    // TODO 5: seekg(0)으로 되감고, 반복문 앞에서 한 번 read 한 뒤
    //         while (io && !io.eof()) 안에서 account가 0이 아닌 레코드만 출력하고 다음 레코드를 read 하세요.
    //         출력 서식: 계좌번호 왼쪽 정렬 폭 10, 이름 왼쪽 정렬 폭 16, 잔액 오른쪽 정렬 폭 10

    // TODO 6: clear() 후 seekg(0, ios::end) 와 tellg() 로 파일 크기를 구해 아래 형식으로 출력하세요.
    //         "3 records, file size 320 bytes (10 x 32)"
    cout << shown << " records\n";
    return 0;
}
