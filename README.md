# CourseScheduler

计算机问题求解期末作业 · 小型院系排课系统

程序读取一个目录中的五张 CSV 表，为每项教学任务分配时段和教室，并在同一目录生成 `schedule.csv`。**重复运行会覆盖该目录中已有的同名结果文件。**

## 编译与运行

以下命令使用 Windows PowerShell。在包含 `main.cpp` 和 `CMakeLists.txt` 的工程根目录执行，任选一种方式即可。编译器使用 MinGW-w64，所用命令需已加入 PATH。

### 方式一　直接用 g++ 编译

```powershell
g++ -std=c++17 -O2 main.cpp io.cpp scheduler.cpp -o CourseScheduler.exe
.\CourseScheduler.exe inputs/group01
Get-Content inputs/group01/schedule.csv
```

### 方式二　使用 CMake 和 Ninja

需要能在终端调用 `cmake`、`ninja`、`gcc` 和 `g++`。首次构建时执行以下命令，无需本机的 CMake 预设文件。

```powershell
cmake -S . -B out/build/Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
cmake --build out/build/Debug
.\out\build\Debug\CourseScheduler.exe inputs/group01
Get-Content inputs/group01/schedule.csv
```

修改源码后重新执行构建命令 `cmake --build out/build/Debug`。只切换数据组时无需重新编译。

## 选择输入数据

程序只接受一个参数，即输入目录的路径。相对路径从终端当前目录算起。路径含空格时用双引号括起来。

工程提供 `inputs/group01` 至 `inputs/group06` 六组数据。例如，使用 CMake 构建的程序运行第四组：

```powershell
.\out\build\Debug\CourseScheduler.exe inputs/group04
Get-Content inputs/group04/schedule.csv
```

每个输入目录需包含以下五个文件。第一行为表头，其余各行按表中列出的顺序填写。

| 文件 | 表头 |
| --- | --- |
| `courses.csv` | `course_id,course_name,teacher_id,class_id` |
| `classes.csv` | `class_id,students` |
| `rooms.csv` | `room_id,capacity` |
| `slots.csv` | `slot_id` |
| `teacher_availability.csv` | `teacher_id,slot_id` |

使用自定义数据时，请沿用样例的编号规则。教师在可用表中首次出现的顺序应为 P1、P2、P3……，班级在班级表中按 G1、G2、G3…… 排列。每项任务引用的教师和班级都应在对应表中出现。时段编号无需连续，程序按 `slots.csv` 的行序判断相邻时段。

## 查看结果

运行成功时，程序直接写文件，终端通常没有提示。有解时按任务编号排序，每项任务占一行。第一组结果的前三行如下。

```csv
course_id,slot_id,room_id
C01,T1,R1
C02,T4,R1
```

无解时，文件中只有一行 `NO SOLUTION`，不含表头。可复制第一组数据到独立目录，将副本中 R3 的容量从 60 改为 54 后运行。此时没有教室能容纳 G3 班的 55 名学生。

若终端显示 `Usage: CourseScheduler <folder>`，请检查是否只传入了一个目录参数。若显示 `Cannot read .../slots.csv`，请检查当前目录、输入路径和文件，程序此次未写入结果。

## 求解方法

程序按课程顺序进行深度优先搜索，依次尝试教师可用的候选时段和容量足够的空闲教室。每次安排后更新教师、班级和教室的占用状态，回溯时撤销。若部分课表的连课惩罚已达到当前最优完整课表的惩罚值，就停止搜索该分支。程序只保留当前课表和最优课表。评分规则、伪代码与复杂度分析见《验收报告.docx》。
