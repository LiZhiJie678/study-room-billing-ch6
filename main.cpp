// 第六章项目：自习室计费单
// 姓名：李智杰  学号：202614870228  C++17
// 在第四章 Time / StudySession 的基础上增加姓名、对象数组和指针查找。
// 前提：输入时间合法，使用记录在同一天内结束。
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

enum class SeatType { Standard, Quiet };

class Time {
public:
    Time(int h = 0, int m = 0);
    int toMinutes() const;
    void show() const;
private:
    int hour, minute;
};

class StudySession {
public:
    // 姓名使用默认参数，第四章的三个参数构造方式仍可使用。
    StudySession(int id, SeatType type, const Time& start,
                 const std::string& name = "");
    StudySession(const StudySession& other) = default;
    int getId() const;
    const std::string& getName() const;
    void setName(const std::string& newName);
    bool finish(const Time& end);
    bool isFinished() const;
    int durationMinutes() const;
    int feeYuan() const;
    void show() const;
private:
    int id;
    SeatType type;
    Time startTime, endTime;
    bool finished;
    std::string name;
};

Time::Time(int h, int m) : hour(h), minute(m) {}
int Time::toMinutes() const { return hour * 60 + minute; }
void Time::show() const {
    const char oldFill = std::cout.fill('0');
    std::cout << std::setw(2) << hour << ':' << std::setw(2) << minute;
    std::cout.fill(oldFill);
}

StudySession::StudySession(int id, SeatType type, const Time& start,
                           const std::string& name)
    : id(id), type(type), startTime(start), endTime(), finished(false), name(name) {}
int StudySession::getId() const { return id; }
const std::string& StudySession::getName() const { return name; }
void StudySession::setName(const std::string& newName) { name = newName; }

bool StudySession::finish(const Time& end) {
    // 先检查再修改。失败时连结束时间也不改变。
    if (finished || end.toMinutes() <= startTime.toMinutes()) return false;
    endTime = end;
    finished = true;
    return true;
}
bool StudySession::isFinished() const { return finished; }
int StudySession::durationMinutes() const {
    return finished ? endTime.toMinutes() - startTime.toMinutes() : 0;
}
int StudySession::feeYuan() const {
    if (!finished) return 0;
    const int rate = (type == SeatType::Standard) ? 2 : 3;
    return ((durationMinutes() + 29) / 30) * rate;
}
void StudySession::show() const {
    std::cout << "编号：" << id << " | 姓名：" << name << " | 类型："
              << (type == SeatType::Standard ? "Standard 标准座" : "Quiet 安静座")
              << " | 开始：";
    startTime.show();
    if (!finished) {
        std::cout << " | 使用中 | 时长：0分钟 | 费用：0元\n";
        return;
    }
    std::cout << " | 结束：";
    endTime.show();
    std::cout << " | 时长：" << durationMinutes() << "分钟"
              << " | 费用：" << feeYuan() << "元\n";
}

// 返回数组元素本身的地址，不返回局部副本的地址。
// n > 0 时 a 必须指向至少有 n 个元素的有效数组。
StudySession* findById(StudySession* a, int n, int id) {
    for (int i = 0; i < n; ++i) {
        if (a[i].getId() == id) return &a[i];
    }
    return nullptr;
}
int countFinished(const StudySession* a, int n) {
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i].isFinished()) ++count;
    }
    return count;
}
int totalFee(const StudySession* a, int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) sum += a[i].feeYuan();
    return sum;
}

// 只通过公开接口检查输出，验证失败调用是否保留原结束时间和费用。
template<class T>
std::string displayOf(const T& object) {
    std::ostringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    object.show();
    std::cout.rdbuf(old);
    return buffer.str();
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "自习室计费单 | 李智杰 | 202614870228\n"
              << "按任务书顺序运行11项必做测试\n\n";
    int passed = 0;
    auto check = [&passed](int no, const std::string& title, bool ok) {
        std::cout << '[' << no << "] " << title << "："
                  << (ok ? "PASS" : "FAIL") << '\n';
        if (ok) ++passed;
    };

    Time zero, t(8, 10);
    check(1, "Time默认值与分钟换算",
          displayOf(zero) == "00:00" && zero.toMinutes() == 0 &&
          displayOf(t) == "08:10" && t.toMinutes() == 490);

    StudySession fresh(1, SeatType::Standard, Time(8, 10), "测试同学");
    check(2, "新记录未结束、时长与费用均为0",
          !fresh.isFinished() && fresh.durationMinutes() == 0 && fresh.feeYuan() == 0);

    StudySession standard(2, SeatType::Standard, Time(8, 10), "张同学");
    StudySession quiet(3, SeatType::Quiet, Time(9, 0), "李同学");
    const bool standardOk = standard.finish(Time(9, 5));
    const bool quietOk = quiet.finish(Time(10, 31));
    check(3, "标准55分钟4元、安静91分钟12元",
          standardOk && quietOk && standard.durationMinutes() == 55 &&
          standard.feeYuan() == 4 && quiet.durationMinutes() == 91 && quiet.feeYuan() == 12);

    StudySession boundary30(4, SeatType::Standard, Time(10, 0));
    StudySession boundary31(5, SeatType::Standard, Time(10, 0));
    const bool at30 = boundary30.finish(Time(10, 30));
    const bool at31 = boundary31.finish(Time(10, 31));
    check(4, "30分钟2元、31分钟4元的边界",
          at30 && at31 && boundary30.feeYuan() == 2 && boundary31.feeYuan() == 4);

    StudySession invalid(6, SeatType::Standard, Time(11, 0));
    const std::string initial = displayOf(invalid);
    const bool equal = invalid.finish(Time(11, 0));
    const bool equalUnchanged = displayOf(invalid) == initial;
    const bool earlier = invalid.finish(Time(10, 59));
    const bool earlyUnchanged = displayOf(invalid) == initial;
    const bool valid = invalid.finish(Time(11, 31));
    check(5, "等于或早于开始时间失败，随后合法结算成功",
          !equal && equalUnchanged && !earlier && earlyUnchanged && valid &&
          invalid.isFinished() && invalid.durationMinutes() == 31 && invalid.feeYuan() == 4);

    const std::string beforeRepeat = displayOf(standard);
    const bool repeated = standard.finish(Time(12, 0));
    check(6, "重复结算失败，原结束时间及费用不变",
          !repeated && displayOf(standard) == beforeRepeat &&
          standard.durationMinutes() == 55 && standard.feeYuan() == 4);

    StudySession records[] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
    };
    const int n = static_cast<int>(sizeof(records) / sizeof(records[0]));
    StudySession* p = findById(records, n, 101);
    check(7, "查找首、末元素及缺失编号",
          p == &records[0] && findById(records, n, 303) == &records[2] &&
          findById(records, n, 999) == nullptr);

    // 复制发生在101号记录结束之前；backup是数组外的独立对象。
    StudySession backup(records[0]);
    const std::string secondBefore = displayOf(records[1]);
    const std::string thirdBefore = displayOf(records[2]);
    const bool byPointer = p != nullptr && p->finish(Time(9, 5));
    check(8, "通过指针只结算records[0]",
          byPointer && records[0].isFinished() && records[0].feeYuan() == 4 &&
          displayOf(records[1]) == secondBefore && displayOf(records[2]) == thirdBefore);

    StudySession* q = findById(records, n, 202);
    const bool secondOk = q != nullptr && q->finish(Time(10, 31));
    const std::string allBefore = displayOf(records[0]) + displayOf(records[1]) + displayOf(records[2]);
    const bool totals = countFinished(records, n) == 2 && totalFee(records, n) == 16;
    const bool emptyTotals = countFinished(records, 0) == 0 && totalFee(records, 0) == 0 &&
        countFinished(nullptr, 0) == 0 && totalFee(nullptr, 0) == 0 &&
        findById(nullptr, 0, 101) == nullptr;
    const bool readOnly = allBefore == displayOf(records[0]) + displayOf(records[1]) + displayOf(records[2]);
    check(9, "规定数据汇总16元、n为0时两项为0",
          secondOk && totals && emptyTotals && readOnly && n - countFinished(records, n) == 1);

    const bool backupWasRunning = !backup.isFinished() && backup.feeYuan() == 0;
    const bool backupOk = backup.finish(Time(8, 40));
    backup.setName("张同学的独立备份");
    check(10, "副本独立结算，backup不计入原数组汇总",
          backupWasRunning && backupOk && backup.durationMinutes() == 30 && backup.feeYuan() == 2 &&
          records[0].durationMinutes() == 55 && records[0].feeYuan() == 4 &&
          records[0].getName() == "张同学" && totalFee(records, n) == 16);

    // 实际交互输入姓名时同样使用getline，而不是cin >> name。
    std::istringstream nameInput("Chen Ming\n");
    std::string completeName;
    std::getline(nameInput, completeName);
    records[2].setName(completeName);
    check(11, "getline、string和显示均保留姓名中的空格",
          records[2].getId() == 303 && records[2].getName() == "Chen Ming" &&
          displayOf(records[2]).find("Chen Ming") != std::string::npos);

    std::cout << "\n规定演示数据：\n";
    for (int i = 0; i < n; ++i) records[i].show();
    std::cout << "已结束：" << countFinished(records, n) << "条 | 使用中："
              << n - countFinished(records, n) << "条 | 总费用：" << totalFee(records, n) << "元\n";
    std::cout << "p == &records[0]：" << (p == &records[0]) << "\n数组外backup：";
    backup.show();
    std::cout << "\n通过测试：" << passed << "/11\n";
    return passed == 11 ? 0 : 1;
}
