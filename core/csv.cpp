// csv.cpp - Doc file CSV luu tu Excel. Phien B - Vu.
#include "csv.h"

using namespace std;

static bool laKhoangTrang(char c) { return c == ' ' || c == '\t' || c == '\r'; }

static string catKhoangTrang(const string& s) {
    int dau = 0, cuoi = (int)s.length() - 1;
    while (dau <= cuoi && laKhoangTrang(s[dau])) dau++;
    while (cuoi >= dau && laKhoangTrang(s[cuoi])) cuoi--;
    return s.substr(dau, cuoi - dau + 1);
}

bool docDong(ifstream& f, string& dong, int& soDong) {
    while (getline(f, dong)) {
        soDong++;
        if (soDong == 1 && dong.substr(0, 3) == "\xEF\xBB\xBF") dong = dong.substr(3);     // BOM cua UTF-8
        dong = catKhoangTrang(dong);
        // dong chi gom dau phay (Excel ghi ra khi co dong trong) cung coi la dong trong
        if (dong.find_first_not_of(",; ") != string::npos) return true;
    }
    return false;
}

void tachCot(const string& dong, string cot[], int toiDa) {
    for (int i = 0; i < toiDa; i++) cot[i] = "";
    int i = 0;
    string o;
    for (int j = 0; j <= (int)dong.length() && i < toiDa; j++) {
        if (j == (int)dong.length() || dong[j] == ',' || dong[j] == ';') {
            cot[i++] = catKhoangTrang(o);
            o = "";
        }
        else o += dong[j];
    }
}
