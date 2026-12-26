// kiem_tra.h - Ham dung chung cho cac file test: dem so ca dat / hong.
#ifndef KIEM_TRA_H
#define KIEM_TRA_H
#include <cstdio>
static int soDat = 0, soHong = 0;
#define KT(dieuKien) do { if (dieuKien) soDat++; else { soHong++; \
    std::printf("  HONG dong %d: %s\n", __LINE__, #dieuKien); } } while (0)
static int tongKet(const char* ten) {
    std::printf("[%s] %s: %d dat, %d hong\n", soHong ? "HONG" : " OK ", ten, soDat, soHong);
    return soHong ? 1 : 0;
}
#endif
