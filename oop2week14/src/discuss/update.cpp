// update.cpp — 14주차 02 토론·검증 · 제공 코드 B (레코드 추가·갱신·삭제)
// 슬라이드 57~69쪽(트랜잭션 처리 프로그램)의 newRecord·updateRecord·deleteRecord를 줄인 코드
//
// 입력은 없습니다. 실행하면 같은 폴더에 ledger.dat를 만듭니다.
#include <iostream>
#include <fstream>
using namespace std;

struct Rec
{
    int number;          // 1~5, 0이면 빈 레코드
    char name[12];
    double balance;
};

const int SLOTS = 5;

// 빈 레코드가 아닌 것만 한 줄로 보여 준다 (처음부터 끝까지 읽기)
void list(fstream& io, const char* tag)
{
    io.seekg(0);
    Rec r;
    int n = 0;
    cout << "[" << tag << "]";
    while (io.read(reinterpret_cast<char*>(&r), sizeof(Rec))) {
        if (r.number != 0) {
            cout << ' ' << r.number << ':' << r.name << '=' << r.balance;
            ++n;
        }
    }
    cout << "  (" << n << " records)\n";
    io.clear();                         // 끝까지 읽어 켜진 eofbit·failbit를 지워 다음 작업이 동작하게 한다
}

// 빈 자리일 때만 쓴다 (newRecord)
bool addRecord(fstream& io, const Rec& r)
{
    Rec old;
    io.clear();
    io.seekg((r.number - 1) * sizeof(Rec));
    io.read(reinterpret_cast<char*>(&old), sizeof(Rec));
    if (io && old.number != 0)                                   // (A) 빈 자리인지 확인
        return false;
    io.clear();
    io.seekp((r.number - 1) * sizeof(Rec));
    io.write(reinterpret_cast<const char*>(&r), sizeof(Rec));
    return true;
}

int main()
{
    // ---- 1) 빈 레코드 5개로 파일 만들기 ----
    {
        ofstream out("ledger.dat", ios::out | ios::binary);
        Rec blank = { 0, "", 0.0 };
        for (int i = 0; i < SLOTS; ++i)
            out.write(reinterpret_cast<const char*>(&blank), sizeof(Rec));
    }
    fstream io("ledger.dat", ios::in | ios::out | ios::binary);
    if (!io) {
        cerr << "cannot open ledger.dat\n";
        return 1;
    }

    // ---- 2) 추가 ----
    addRecord(io, Rec{ 1, "Kim", 100 });
    addRecord(io, Rec{ 2, "Lee", 200 });
    addRecord(io, Rec{ 3, "Park", 300 });
    addRecord(io, Rec{ 4, "Choi", 400 });
    list(io, "start");

    // ---- 3) 갱신: 3번 잔액 +50 (updateRecord) ----
    Rec r;
    io.seekg((3 - 1) * sizeof(Rec));
    io.read(reinterpret_cast<char*>(&r), sizeof(Rec));
    r.balance += 50;
    io.seekp((3 - 1) * sizeof(Rec));                             // 읽은 자리로 다시
    io.write(reinterpret_cast<const char*>(&r), sizeof(Rec));    // 레코드 크기만큼 쓰기
    list(io, "update 3");

    // ---- 4) 이미 있는 자리에 추가 시도 ----
    bool ok = addRecord(io, Rec{ 3, "Han", 999 });
    cout << "add 3 Han: " << (ok ? "ok" : "slot in use") << '\n';
    list(io, "after add");

    // ---- 5) 삭제: 2번을 빈 레코드로 (deleteRecord) ----
    Rec blank = { 0, "", 0.0 };
    io.seekp((2 - 1) * sizeof(Rec));
    io.write(reinterpret_cast<const char*>(&blank), sizeof(Rec));
    list(io, "delete 2");
    io.close();

    // ---- 6) 다시 열어 추가 (프로그램을 다시 실행한 것과 같다) ----
    fstream again("ledger.dat", ios::in | ios::out | ios::binary);  // (B) 열기 모드
    addRecord(again, Rec{ 5, "Jung", 500 });
    list(again, "reopen");
    return 0;
}
