#include <iostream>
#include <string>
using namespace std;

int main() {
    // boolalpha：让 cout 把布尔值打印成 true / false，而不是 1 / 0
    cout << boolalpha;

    // ===================== 布尔表达式演示 =====================
    string command = "/look";

    cout << "指令是否等于'/quit'? " << (command == "/quit") << endl;
    cout << "指令是否等于'/look'? " << (command == "/look") << endl;
    cout << "等级评估(15 > 10)? " << (15 > 10) << endl;

    // ===================== 指令循环：if / else-if 分支 =====================
    cout << "\n输入指令（/go 移动，/look 观察，/get 拾取，/quit 退出）：" << endl;
    while (true) {
        cout << "> ";
        getline(cin, command);

        if (command.empty()) {
            continue;
        }

        if (command == "/go") { // 评估分支 1
            cout << "执行移动逻辑..." << endl;
        } else if (command == "/look") { // 分支 1 评估为假，则评估分支 2
            cout << "执行观察逻辑..." << endl;
        } else if (command == "/get") { // 前序分支均为假，则评估分支 3
            cout << "执行拾取逻辑..." << endl;
        } else if (command == "/quit") { // 退出指令
            cout << "再见，江湖路远！" << endl;
            break;
        } else { // 所有分支评估均为假，执行缺省逻辑
            cout << "无效的指令！" << endl;
        }
    }

    return 0;
}
