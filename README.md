# 自习室计费单：第六章项目

姓名：李智杰  
学号：202614870228  
语言标准：C++17  
拓展方向：B，二维数组座位图。

## 功能

本项目在第四章的 `Time` 和 `StudySession` 类基础上扩展。保留按30分钟向上取整的计费规则：Standard 每段2元，Quiet 每段3元。合法结束时间必须晚于开始时间，记录仅限同一天；重复结算或非法先后顺序均返回 `false`，且对象状态不变。

新增功能：

1. 对象数组保存101、202、303三条不同编号记录。
2. `std::string name` 保存姓名，提供 `getId()`、`getName()`、`setName()`。
3. `findById(StudySession* a, int n, int id)` 返回对应数组元素的地址，未找到返回 `nullptr`；使用前检查空指针，再执行 `p->finish(...)`。
4. `countFinished(const StudySession* a, int n)`、`totalFee(const StudySession* a, int n)` 只读遍历前n条记录，n为0时返回0。
5. 独立程序 `extension_seats.cpp` 用 `int seats[2][3]` 显示座位图并统计空位，0为空闲、1为占用。

程序使用规定数据演示并执行测试，不依赖交互输入。姓名输入示例使用 `std::getline`，保留 `Chen Ming` 中的空格。

## 文件

| 文件 | 用途 |
| --- | --- |
| `main.cpp` | 类、数组函数、规定演示及11项必做测试 |
| `extension_seats.cpp` | 拓展B的独立源码及3项测试 |
| `design.pdf` | 一页对象数组、指针、副本关系图与四问说明 |
| `results.txt` | 主程序实际运行输出 |
| `extension_results.txt` | 拓展程序实际运行输出 |
| `README.md` | 功能、运行、测试和GitHub记录 |

两个源码各有一个 `main()`，需要分别编译，不能一起链接成同一个可执行文件。

## 编译与运行

源文件保存为UTF-8。需要支持C++17的编译器。

Windows 11 / PowerShell（已安装g++时）：

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o build/study_room.exe
.\build\study_room.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic extension_seats.cpp -o build/extension_seats.exe
.\build\extension_seats.exe
```

Linux / macOS（已安装g++时）：

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o build/study_room
./build/study_room
g++ -std=c++17 -Wall -Wextra -Wpedantic extension_seats.cpp -o build/extension_seats
./build/extension_seats
```

若Windows终端显示中文乱码，可先在终端执行 `chcp 65001`。这只影响显示编码，不影响计费逻辑。

## 测试结果摘要

本轮实际验证环境：Linux，g++ 14.2.0，C++17；添加 `-Wall -Wextra -Wpedantic -Werror` 编译，两个程序均通过。未在Windows编译器上实测。

| 任务书序号 | 检查内容 | 结果 |
| --- | --- | --- |
| 1 | 默认Time为00:00/0分钟，08:10为490分钟 | PASS |
| 2 | 新记录使用中，时长和费用均为0 | PASS |
| 3 | 标准55分钟4元，安静91分钟12元 | PASS |
| 4 | 标准30分钟2元，31分钟4元 | PASS |
| 5 | 结束时间等于/早于开始均失败，之后合法结束成功 | PASS |
| 6 | 重复结算失败，原结束时间和费用不变 | PASS |
| 7 | 首末元素返回对应地址，999返回nullptr | PASS |
| 8 | 指针结算101号只改变records[0] | PASS |
| 9 | 已结束2条、使用中1条、总费用16元；n为0统计为0 | PASS |
| 10 | 未结束时复制backup，原记录4元、副本2元；汇总仍为16元 | PASS |
| 11 | 通过getline和string保留并完整显示Chen Ming | PASS |

拓展B另外验证混合、全空、全占用三种座位图，空位数分别为3、6、0，结果3/3通过。全部测试的实际输出保存在两个results文件中，任一测试失败时程序返回非0退出码。

## 设计说明

`records`含三个独立的`StudySession`对象。`p`保存`records[0]`的地址，所以`p->finish(...)`操作的就是原数组元素。`backup(records[0])`复制对象各成员，其中`std::string`按值复制并自行管理存储；`backup`位于数组之外，独立结算，不参与数组汇总。详细关系图和四问回答见一页`design.pdf`。

计费段数用整数式`(durationMinutes() + 29) / 30`计算。`finish`先检查状态和时间顺序，再更新`endTime`与`finished`，避免失败调用留下部分修改。

## 拓展方向

本次完成B：二维数组座位图。二维数组第二维固定为3，函数参数写作`const int seats[][COLS]`，用两层循环访问并统计。座位图用于演示独立的二维数组功能，不虚构与使用记录之间的自动绑定。

## GitHub

仓库地址：https://github.com/LiZhiJie678/study-room-billing-ch6

本次代码与设计提交：`69d1aa255243ae9290e8963ec5c1290397b678bc`  
提交链接：https://github.com/LiZhiJie678/study-room-billing-ch6/commit/69d1aa255243ae9290e8963ec5c1290397b678bc

第四章基线导入：`ba34a6e8145d25f2f944c4aa61b414e61c6ab365`  
基线链接：https://github.com/LiZhiJie678/study-room-billing-ch6/commit/ba34a6e8145d25f2f944c4aa61b414e61c6ab365

上述均为真实GitHub提交。README中的“本次提交”固定指向通过验证的第六章代码、设计与测试输出；README的后续整理另外形成文档提交。

## 提交核对

按任务书打包为 `202614870228_李智杰_第六章项目.zip`，包含`main.cpp`、拓展源码、`README.md`及一页`design.pdf`，并附两个实际测试输出文件。GitHub仓库地址和真实提交记录已补齐；私有仓库需要给老师配置访问权限。
