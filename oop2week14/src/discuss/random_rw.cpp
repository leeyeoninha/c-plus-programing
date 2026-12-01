// random_rw.cpp — 14주차 02 토론·검증 · 제공 코드 A (랜덤 접근 파일 만들기·쓰기·읽기)
// 슬라이드 28~56쪽: 고정 길이 레코드, write/read, reinterpret_cast, seekp/seekg, 순차 읽기
//
// 입력은 없습니다. 실행하면 같은 폴더에 bank.dat를 만듭니다.
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

struct Account
{
    int number;          // 계좌번호 1~10, 0이면 빈 레코드
    char name[12];       // 고정 길이 이름 (std::string을 쓰지 않는다)
    double balance;
};

const int SLOTS = 10;

int main()
{
    cout << fixed << setprecision(2);

    // ---- 1) 빈 레코드 10개로 파일 만들기 (슬라이드 43~44쪽) ----
    {
        ofstream out("bank.dat", ios::out | ios::binary);
        Account blank = { 0, "", 0.0 };
        for (int i = 0; i < SLOTS; ++i)
            out.write(reinterpret_cast<const char*>(&blank), sizeof(Account));
    }

    fstream io("bank.dat", ios::in | ios::out | ios::binary);
    if (!io) {
        cerr << "cannot open bank.dat\n";
        return 1;
    }
    io.seekg(0, ios::end);
    cout << "sizeof(Account)=" << sizeof(Account) << " file=" << io.tellg() << '\n';

    // ---- 2) 계좌번호 자리에 바로 쓰기 (슬라이드 46~51쪽) ----
    const Account data[3] = {
        { 7, "Kim", 350.0 },
        { 2, "Lee", 120.5 },
        { 10, "Park", -20.0 }
    };
    for (const Account& a : data) {
        io.seekp((a.number - 1) * sizeof(Account));                    // (A) 위치 계산
        io.write(reinterpret_cast<const char*>(&a), sizeof(Account));
    }
    io.seekg(0, ios::end);
    cout << "after write file=" << io.tellg() << '\n';

    // ---- 3) 처음부터 순서대로 읽으며 빈 레코드 건너뛰기 (슬라이드 53~55쪽) ----
    io.seekg(0);
    Account a;
    io.read(reinterpret_cast<char*>(&a), sizeof(Account));             // 먼저 한 번 읽기
    while (io && !io.eof()) {                                          // (B)
        if (a.number != 0)
            cout << "  slot " << setw(2) << a.number << ": "
                 << left << setw(6) << a.name << right << setw(8) << a.balance << '\n';
        io.read(reinterpret_cast<char*>(&a), sizeof(Account));         // 다음 레코드
    }
    cout << "last gcount=" << io.gcount() << '\n';

    // ---- 4) 계좌번호로 바로 찾기 ----
    io.clear();                                                        // (C) eofbit·failbit 지우기
    io.seekg((7 - 1) * sizeof(Account));
    io.read(reinterpret_cast<char*>(&a), sizeof(Account));
    if (io && a.number != 0)
        cout << "find 7 -> " << a.number << ' ' << a.name << ' ' << a.balance << '\n';
    else
        cout << "find 7 -> empty\n";
    return 0;
}
