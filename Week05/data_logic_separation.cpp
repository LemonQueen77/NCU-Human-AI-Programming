#include <iostream>
#include <string>

int main() {
    // 数据：只负责存储内容
    std::string location_name = "扬州广场";
    std::string description_text = "，这里人来人往，热闹非凡。";

    // 逻辑：负责处理数据，动态生成结果
    std::string location_description = location_name + description_text;

    // 输出验证
    std::cout << location_description << std::endl;

    return 0;
}
