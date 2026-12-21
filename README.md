# CourseScheduler

## 计算机问题求解期末作业

搜索函数伪代码：


bool dfs(int depth)
{
    // 所有课程均已安排
    if (depth == courses.size())
        return true;

    Course& course = courses[depth];

    for (每个时段 t)
    {
        if (教师在该时段不可用)
            continue;

        if (教师或班级已被占用)
            continue;

        for (每间教室 r)
        {
            if (教室容量不足或已被占用)
                continue;

            标记教师、班级、教室为占用;
            将当前安排加入课表;

            if (dfs(depth + 1))
                return true;

            撤销当前安排;
            恢复教师、班级、教室的占用状态;
        }
    }

    return false;
}
