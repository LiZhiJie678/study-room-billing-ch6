// 拓展B：二维数组表示两行三列座位。0为空闲，1为占用。
#include <iostream>

const int ROWS = 2;
const int COLS = 3;

int countEmpty(const int seats[][COLS], int rows) {
    int empty = 0;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (seats[row][col] == 0) ++empty;
        }
    }
    return empty;
}

void showSeats(const int seats[][COLS], int rows) {
    std::cout << "座位图（0=空闲，1=占用）\n";
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < COLS; ++col) {
            std::cout << seats[row][col] << (col + 1 == COLS ? '\n' : ' ');
        }
    }
    std::cout << "空闲：" << countEmpty(seats, rows) << "个\n";
}

int main() {
    int seats[2][3] = {{1, 0, 1}, {0, 1, 0}};
    const int allEmpty[2][3] = {{0, 0, 0}, {0, 0, 0}};
    const int allOccupied[2][3] = {{1, 1, 1}, {1, 1, 1}};
    int passed = 0;
    auto check = [&passed](const char* title, bool ok) {
        std::cout << title << "：" << (ok ? "PASS" : "FAIL") << '\n';
        if (ok) ++passed;
    };
    std::cout << "拓展B：二维座位图 | 李智杰 | 202614870228\n";
    showSeats(seats, ROWS);
    check("混合座位空闲3个", countEmpty(seats, ROWS) == 3);
    check("全部空闲6个", countEmpty(allEmpty, ROWS) == 6);
    check("全部占用空闲0个", countEmpty(allOccupied, ROWS) == 0);
    std::cout << "通过测试：" << passed << "/3\n";
    return passed == 3 ? 0 : 1;
}
