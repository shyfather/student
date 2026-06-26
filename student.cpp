#include <iostream>   // 引入输入输出流头文件，支持 cin、cout
#include <vector>     // 引入动态数组 vector 容器
#include <string>     // 引入字符串类 string
#include <algorithm>  // 引入算法库，使用其中的 sort 函数
#include <fstream>    // 引入文件流，支持文件读写
#include <iomanip>    // 引入输入输出格式控制，如 setw 设置字段宽度
#include <clocale>
#include <windows.h>

// 计算 UTF-8 字符串的显示宽度，中文等全角字符近似为两列宽
static int utf8DisplayWidth(const std::string& s) {
    int width = 0;
    for (size_t i = 0; i < s.size(); ) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) {
            width += 1;
            i += 1;
        } else if ((c >> 5) == 0x6) {
            width += 2;
            i += 2;
        } else if ((c >> 4) == 0xE) {
            width += 2;
            i += 3;
        } else if ((c >> 3) == 0x1E) {
            width += 2;
            i += 4;
        } else {
            width += 1;
            i += 1;
        }
    }
    return width;
}

static std::string padRight(const std::string& s, int fieldWidth) {
    int len = utf8DisplayWidth(s);
    if (len >= fieldWidth) {
        return s;
    }
    return s + std::string(fieldWidth - len, ' ');
}

// ---------- 学生类 ----------
class Student {
private:                // 私有成员，外部不可直接访问
    int id;            // 学号
    std::string name;  // 姓名
    int age;           // 年龄
    double score;      // 成绩

public:
    // 默认构造函数：初始化列表给各成员一个默认值
    Student() : id(0), age(0), score(0.0) {}

    // 带参数的构造函数：方便创建时直接赋初值
    Student(int id, const std::string& name, int age, double score)
        : id(id), name(name), age(age), score(score) {}

    // ---------- Getter 方法，用于获取私有成员的值 ----------
    int getId() const { return id; }                 // 返回学号
    std::string getName() const { return name; }     // 返回姓名
    int getAge() const { return age; }               // 返回年龄
    double getScore() const { return score; }        // 返回成绩

    // ---------- Setter 方法，用于修改私有成员的值 ----------
    void setName(const std::string& newName) { name = newName; }
    void setAge(int newAge) { age = newAge; }
    void setScore(double newScore) { score = newScore; }

    // 在控制台显示一个学生的信息（格式化输出）
    void display() const {
        // 使用 padRight 处理姓名中文对齐
        std::cout << std::left << std::setw(8) << id
                  << padRight(name, 15)
                  << std::setw(6) << age
                  << std::setw(8) << score << std::endl;

        // 旧实现（保留为注释备份）
        // std::cout << std::left << std::setw(8) << id
        //           << std::setw(15) << name
        //           << std::setw(6) << age
        //           << std::setw(8) << score << std::endl;
    }
};

// ---------- 学生管理类 ----------
class StudentManager {
private:
    std::vector<Student> students;            // 用动态数组保存所有学生对象
    const std::string filename = "students.txt"; // 数据保存的文件名

    // 根据学号查找学生在 vector 中的下标，找不到返回 -1
    int findIndexById(int id) const {
        for (size_t i = 0; i < students.size(); ++i) { // 遍历所有学生
            if (students[i].getId() == id)             // 学号匹配
                return static_cast<int>(i);            // 返回下标（转为 int）
        }
        return -1;  // 没找到返回 -1
    }

public:
    // 从文件加载数据到 students 容器
    void loadFromFile() {
        std::ifstream inFile(filename);   // 打开输入文件流
        if (!inFile) {                   // 文件不存在则提示
            std::cout << "未找到数据文件，将创建新系统。" << std::endl;
            return;
        }

        students.clear();                // 清空原有数据
        int id, age;
        std::string name;
        double score;
        // 循环读取文件中的学号、姓名、年龄、成绩
        while (inFile >> id >> name >> age >> score) {
            students.emplace_back(id, name, age, score); // 用读取的数据构造 Student 并添加
        }
        inFile.close();                  // 关闭文件
        std::cout << "成功从文件加载 " << students.size() << " 条学生记录。" << std::endl;
    }

    // 将当前所有学生数据保存到文件
    void saveToFile() const {
        std::ofstream outFile(filename); // 打开输出文件流（会覆盖原有内容）
        if (!outFile) {
            std::cerr << "无法打开文件进行保存！" << std::endl;
            return;
        }
        for (const auto& s : students) { // 遍历所有学生
            // 按格式写入学号 姓名 年龄 成绩，每个字段用空格分隔
            outFile << s.getId() << " " << s.getName() << " "
                    << s.getAge() << " " << s.getScore() << std::endl;
        }
        outFile.close();                // 关闭文件
        std::cout << "数据已保存到 " << filename << std::endl;
    }

    // 添加学生
    void addStudent() {
        int id, age;
        std::string name;
        double score;

        std::cout << "请输入学号: ";
        std::cin >> id;                     // 输入学号
        if (findIndexById(id) != -1) {      // 检查学号是否已存在
            std::cout << "学号 " << id << " 已存在，添加失败！" << std::endl;
            return;                         // 存在则直接返回
        }
        std::cout << "请输入姓名: ";
        std::cin >> name;
        std::cout << "请输入年龄: ";
        std::cin >> age;
        std::cout << "请输入成绩: ";
        std::cin >> score;

        students.emplace_back(id, name, age, score); // 添加到容器末尾
        std::cout << "学生添加成功！" << std::endl;
    }

    // 删除学生（根据学号）
    void deleteStudent() {
        int id;
        std::cout << "请输入要删除的学生学号: ";
        std::cin >> id;
        int index = findIndexById(id);      // 查找下标
        if (index == -1) {
            std::cout << "未找到学号为 " << id << " 的学生！" << std::endl;
            return;
        }
        students.erase(students.begin() + index); // 删除该元素
        std::cout << "学生删除成功！" << std::endl;
    }

    // 修改学生信息
    void modifyStudent() {
        int id;
        std::cout << "请输入要修改的学生学号: ";
        std::cin >> id;
        int index = findIndexById(id);
        if (index == -1) {
            std::cout << "未找到学号为 " << id << " 的学生！" << std::endl;
            return;
        }

        Student& stu = students[index];     // 获取该学生的引用，方便修改
        std::cout << "当前信息: ";
        stu.display();                      // 显示当前信息
        std::cout << "请选择要修改的字段:\n";
        std::cout << "1. 姓名\n2. 年龄\n3. 成绩\n0. 取消\n";
        int choice;
        std::cin >> choice;
        std::cin.ignore(); // 忽略输入缓冲区中的换行符，防止影响后续 getline

        switch (choice) {
            case 1: {
                std::string newName;
                std::cout << "请输入新姓名: ";
                std::getline(std::cin, newName); // 用 getline 读取带空格的姓名
                stu.setName(newName);            // 更新姓名
                break;
            }
            case 2: {
                int newAge;
                std::cout << "请输入新年龄: ";
                std::cin >> newAge;
                stu.setAge(newAge);
                break;
            }
            case 3: {
                double newScore;
                std::cout << "请输入新成绩: ";
                std::cin >> newScore;
                stu.setScore(newScore);
                break;
            }
            case 0:
                return;                     // 取消修改
            default:
                std::cout << "无效选择！" << std::endl;
                return;
        }
        std::cout << "修改成功！" << std::endl;
    }

    // 查询学生（按学号或姓名）
    void queryStudent() const {
        std::cout << "查询方式:\n1. 按学号\n2. 按姓名\n";
        int choice;
        std::cin >> choice;
        if (choice == 1) {
            int id;
            std::cout << "请输入学号: ";
            std::cin >> id;
            int index = findIndexById(id);
            if (index == -1) {
                std::cout << "未找到该学生！" << std::endl;
                return;
            }
            students[index].display();      // 显示该学生信息
        } else if (choice == 2) {
            std::string name;
            std::cout << "请输入姓名: ";
            std::cin >> name;
            bool found = false;
            for (const auto& s : students) {
                if (s.getName() == name) {  // 找到姓名匹配的所有学生
                    s.display();
                    found = true;
                }
            }
            if (!found) {
                std::cout << "未找到姓名为 " << name << " 的学生！" << std::endl;
            }
        } else {
            std::cout << "无效选择！" << std::endl;
        }
    }

    // 显示所有学生
    void displayAll() const {
        if (students.empty()) {
            std::cout << "系统中暂无学生记录。" << std::endl;
            return;
        }
        // 打印表头，使用 padRight 处理中文显示宽度
        std::cout << padRight("学号", 8)
                  << padRight("姓名", 15)
                  << padRight("年龄", 6)
                  << padRight("成绩", 8) << std::endl;
        std::cout << "----------------------------------------" << std::endl;
        for (const auto& s : students) {
            s.display();                    // 调用 Student 的 display 输出一行
        }

        // 旧实现表头（保留为注释备份）
        // std::cout << std::left << std::setw(8) << "学号"
        //           << std::setw(15) << "姓名"
        //           << std::setw(6) << "年龄"
        //           << std::setw(8) << "成绩" << std::endl;
    }

    // 按成绩排序
    void sortByScore() {
        if (students.size() < 2) {
            std::cout << "记录数不足，无需排序。" << std::endl;
            return;
        }
        std::cout << "排序方式: 1. 升序  2. 降序\n";
        int order;
        std::cin >> order;
        if (order == 1) {
            // 使用 lambda 表达式定义比较规则：成绩从小到大
            std::sort(students.begin(), students.end(),
                      [](const Student& a, const Student& b) {
                          return a.getScore() < b.getScore();
                      });
            std::cout << "已按成绩升序排序。" << std::endl;
        } else if (order == 2) {
            // 成绩从大到小
            std::sort(students.begin(), students.end(),
                      [](const Student& a, const Student& b) {
                          return a.getScore() > b.getScore();
                      });
            std::cout << "已按成绩降序排序。" << std::endl;
        } else {
            std::cout << "无效选择！" << std::endl;
        }
    }

    // 统计信息
    void statistics() const {
        if (students.empty()) {
            std::cout << "无数据，无法统计。" << std::endl;
            return;
        }
        double total = 0.0;
        double maxScore = students[0].getScore(); // 假设第一个的成绩作为初始值
        double minScore = students[0].getScore();
        for (const auto& s : students) {
            total += s.getScore();                // 累加总分
            if (s.getScore() > maxScore) maxScore = s.getScore();  // 更新最高分
            if (s.getScore() < minScore) minScore = s.getScore();  // 更新最低分
        }
        double avg = total / students.size();     // 计算平均分
        std::cout << "学生总数: " << students.size() << std::endl;
        std::cout << "平均成绩: " << avg << std::endl;
        std::cout << "最高成绩: " << maxScore << std::endl;
        std::cout << "最低成绩: " << minScore << std::endl;
    }
};

// ---------- 主菜单函数 ----------
void showMenu() {
    std::cout << "\n========= 学生管理系统 =========\n";
    std::cout << "1. 添加学生\n";
    std::cout << "2. 删除学生\n";
    std::cout << "3. 修改学生信息\n";
    std::cout << "4. 查询学生\n";
    std::cout << "5. 显示所有学生\n";
    std::cout << "6. 按成绩排序\n";
    std::cout << "7. 统计信息\n";
    std::cout << "8. 保存数据到文件\n";
    std::cout << "0. 退出系统\n";
    std::cout << "请选择操作: ";
}

// ---------- 主函数 ----------
int main() {
    SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	setlocale(LC_ALL, ".UTF8");
    StudentManager manager;          // 创建学生管理对象
    manager.loadFromFile();          // 程序启动时自动加载已有的文件数据

    int choice;
    do {
        showMenu();                  // 显示菜单
        std::cin >> choice;          // 读取用户选择
        std::cout << std::endl;

        switch (choice) {
            case 1: manager.addStudent();    break; // 调用添加功能
            case 2: manager.deleteStudent(); break;
            case 3: manager.modifyStudent(); break;
            case 4: manager.queryStudent();  break;
            case 5: manager.displayAll();    break;
            case 6: manager.sortByScore();   break;
            case 7: manager.statistics();    break;
            case 8: manager.saveToFile();    break;
            case 0:
                // 退出前提示是否保存
                std::cout << "确定要退出吗？所有未保存的修改将丢失。\n";
                std::cout << "是否保存后退出？(y/n): ";
                char saveChoice;
                std::cin >> saveChoice;
                if (saveChoice == 'y' || saveChoice == 'Y') {
                    manager.saveToFile();    // 用户确认保存
                }
                std::cout << "感谢使用，再见！" << std::endl;
                break;
            default:
                std::cout << "无效选项，请重新输入！" << std::endl;
        }
    } while (choice != 0);           // 循环直到用户选择退出

    return 0;                        // 程序正常结束
}