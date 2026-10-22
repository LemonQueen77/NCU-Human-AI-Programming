#include <iostream>
#include <string>

int main() {
    // 数据：地点名称
    std::string location_name = "扬州广场";

    // 逻辑：通过拼接动态生成描述
    std::string location_description = location_name + "，这里人来人往，热闹非凡。";

    // 输出验证
    std::cout << location_description << std::endl;

    return 0;
}
