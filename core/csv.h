// csv.h - Doc file CSV luu tu Excel. Phien B - Vu.
#ifndef CSV_H
#define CSV_H

#include <fstream>
#include <string>

// Doc 1 dong co noi dung (bo qua dong trong, bo ky tu \r va BOM ma Excel them vao).
// soDong duoc tang theo so dong da doc trong file. Tra ve false khi het file.
bool docDong(std::ifstream& f, std::string& dong, int& soDong);

// Tach dong theo dau ',' (hoac ';' neu Excel dung dinh dang Viet Nam), bo khoang trang hai dau.
// Ghi vao cot[0..toiDa-1], cot thieu thi de rong.
void tachCot(const std::string& dong, std::string cot[], int toiDa);

#endif
