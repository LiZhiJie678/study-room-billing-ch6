// 第四章课后项目：自习室计费单
// 姓名：李智杰    学号：202614870228
// C++17；输入时间均合法，记录仅限同一天。
#include <iostream>
#include <iomanip>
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
    StudySession(int id, SeatType type, const Time& start);
    StudySession(const StudySession& other) = default;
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
};

Time::Time(int h, int m) : hour(h), minute(m) {}
int Time::toMinutes() const { return hour * 60 + minute; }
void Time::show() const {
    // 恢复填充字符，避免影响后续输出。
    const char oldFill = std::cout.fill('0');
    std::cout << std::setw(2) << hour << ':' << std::setw(2) << minute;
    std::cout.fill(oldFill);
}

StudySession::StudySession(int id, SeatType type, const Time& start)
    : id(id), type(type), startTime(start), endTime(), finished(false) {}

bool StudySession::finish(const Time& end) {
    // 先检查，再修改：失败时保留对象全部状态。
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
    std::cout << "编号：" << id << " | 类型："
              << (type == SeatType::Standard ? "Standard 标准座" : "Quiet 安静座")
              << " | 开始：";
    startTime.show();
    if (!finished) {
        std::cout << " | 使用中／待结算\n";
        return;
    }
    std::cout << " | 结束：";
    endTime.show();
    std::cout << " | 时长：" << durationMinutes() << "分钟"
              << " | 费用：" << feeYuan() << "元\n";
}

// 测试辅助函数：仅使用公开接口捕获输出，便于验证格式及状态不变。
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
    std::cout << "自习室计费单 | 姓名：李智杰 | 学号：202614870228\n"
              << "标准：C++17；以下为程序实际运行的8项测试。\n";
    int passed = 0;
    auto check = [&passed](bool ok) {
        std::cout << "测试结论：" << (ok ? "PASS" : "FAIL") << "\n\n";
        if (ok) ++passed;
    };

    std::cout << "[1] 默认Time和Time(8,10)\n";
    Time zero, t(8, 10);
    zero.show(); std::cout << " / " << zero.toMinutes() << "分钟\n";
    t.show(); std::cout << " / " << t.toMinutes() << "分钟\n";
    check(displayOf(zero) == "00:00" && zero.toMinutes() == 0 &&
          displayOf(t) == "08:10" && t.toMinutes() == 490);

    // 严格遵循指定演示顺序：结束s1之前先复制backup。
    StudySession s1(101, SeatType::Standard, Time(8, 10));
    StudySession backup(s1);
    std::cout << "[2] 新建、尚未结束的记录\n";
    s1.show();
    std::cout << "isFinished=" << s1.isFinished()
              << ", durationMinutes=" << s1.durationMinutes()
              << ", feeYuan=" << s1.feeYuan() << '\n';
    check(!s1.isFinished() && s1.durationMinutes() == 0 && s1.feeYuan() == 0 &&
          displayOf(s1).find("使用中／待结算") != std::string::npos);

    const bool s1Ok = s1.finish(Time(9, 5));
    const bool copyStillRunning = !backup.isFinished() &&
        backup.durationMinutes() == 0 && backup.feeYuan() == 0;
    const bool backupOk = backup.finish(Time(8, 40));
    StudySession s2(202, SeatType::Quiet, Time(9, 0));
    const bool s2Ok = s2.finish(Time(10, 31));

    std::cout << "[3] 标准座08:10-09:05\nfinish=" << s1Ok << '\n';
    s1.show();
    check(s1Ok && s1.isFinished() && s1.durationMinutes() == 55 && s1.feeYuan() == 4);

    std::cout << "[4] 安静座09:00-10:31\nfinish=" << s2Ok << '\n';
    s2.show();
    check(s2Ok && s2.isFinished() && s2.durationMinutes() == 91 && s2.feeYuan() == 12);

    std::cout << "[5] 标准座30分钟与31分钟的计费边界\n";
    StudySession a(301, SeatType::Standard, Time(10, 0));
    StudySession b(302, SeatType::Standard, Time(10, 0));
    const bool aOk = a.finish(Time(10, 30));
    const bool bOk = b.finish(Time(10, 31));
    a.show(); b.show();
    check(aOk && bOk && a.durationMinutes() == 30 && a.feeYuan() == 2 &&
          b.durationMinutes() == 31 && b.feeYuan() == 4);

    std::cout << "[6] 结束时间等于或早于开始时间，随后合法结算\n";
    StudySession invalid(401, SeatType::Standard, Time(11, 0));
    const std::string initial = displayOf(invalid);
    const bool equal = invalid.finish(Time(11, 0));
    const bool equalUnchanged = displayOf(invalid) == initial && !invalid.isFinished()
        && invalid.durationMinutes() == 0 && invalid.feeYuan() == 0;
    std::cout << "等于开始：finish=" << equal << '\n'; invalid.show();
    const bool earlier = invalid.finish(Time(10, 59));
    const bool earlyUnchanged = displayOf(invalid) == initial && !invalid.isFinished()
        && invalid.durationMinutes() == 0 && invalid.feeYuan() == 0;
    std::cout << "早于开始：finish=" << earlier << '\n'; invalid.show();
    const bool valid = invalid.finish(Time(11, 31));
    std::cout << "合法重试：finish=" << valid << '\n'; invalid.show();
    check(!equal && equalUnchanged && !earlier && earlyUnchanged && valid &&
          invalid.isFinished() && invalid.durationMinutes() == 31 && invalid.feeYuan() == 4);

    std::cout << "[7] 已结束记录再次finish\n";
    const std::string before = displayOf(s1);
    std::cout << "调用前："; s1.show();
    const bool repeated = s1.finish(Time(12, 0));
    std::cout << "再次finish=" << repeated << "\n调用后："; s1.show();
    check(!repeated && displayOf(s1) == before && s1.isFinished() &&
          s1.durationMinutes() == 55 && s1.feeYuan() == 4);

    std::cout << "[8] 复制对象独立结算\n"
              << "s1结束后、backup结束前，backup仍使用中且查询均为0："
              << copyStillRunning << "\nbackup.finish=" << backupOk << '\n';
    std::cout << "s1："; s1.show();
    std::cout << "backup："; backup.show();
    check(copyStillRunning && backupOk && backup.isFinished() &&
          s1.durationMinutes() == 55 && s1.feeYuan() == 4 &&
          backup.durationMinutes() == 30 && backup.feeYuan() == 2);

    std::cout << "通过测试：" << passed << "/8\n";
    return passed == 8 ? 0 : 1;
}
