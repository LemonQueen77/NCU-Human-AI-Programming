#include <iostream>
#include <map>
#include <string>
#include <cstdlib>

// 地点结构体：description 是描述文本，exits 是出口字典（方向 -> 地点ID）
struct Location {
    std::string description;
    std::map<std::string, std::string> exits;
};

int main() {
    // ===================== 世界容器 =====================
    std::map<std::string, Location> world;

    // ---------- 扬州城中央广场（出生点） ----------
    world["square"].description =
        "月色如水，扬州城中央广场青石铺地，四周酒旗招展。\n"
        "一个说书先生正敲着醒木，讲那段失传的《碧血剑谱》。\n"
        "你，一个初出茅庐的少年侠客，按了按腰间的旧剑，踏入了江湖。";
    world["square"].exits["north"] = "teahouse";
    world["square"].exits["east"]  = "weapon_shop";
    world["square"].exits["west"]  = "alley";

    // ---------- 听雨茶楼（一楼） ----------
    world["teahouse"].description =
        "「听雨茶楼」内茶香袅袅，二楼临窗处有位青衫文士独酌。\n"
        "江湖传闻，他三年前一剑退敌于洞庭，如今却只肯与人谈茶。\n"
        "掌柜的抬眼打量你：「客官，来壶雨前龙井？」";
    world["teahouse"].exits["south"] = "square";
    world["teahouse"].exits["up"]    = "teahouse_second_floor";

    // ---------- 听雨茶楼（二楼） ----------
    world["teahouse_second_floor"].description =
        "茶楼二层风从窗入，青衫文士放下酒杯，缓缓抬眼：\n"
        "「少侠眉宇间有杀气，也有侠气……可愿坐下，听完这个故事？」";
    world["teahouse_second_floor"].exits["down"] = "teahouse";

    // ---------- 寒铁坊（兵器铺） ----------
    world["weapon_shop"].description =
        "「寒铁坊」炉火熊熊，墙上挂满刀枪剑戟，寒光逼人。\n"
        "独臂老铁匠眯着眼看你：「小店不卖凡铁，只卖缘分。\n"
        "少侠若出得起价钱，老夫替你重铸那柄旧剑。」";
    world["weapon_shop"].exits["west"] = "square";

    // ---------- 西巷 ----------
    world["alley"].description =
        "西巷窄而幽深，墙头荒草摇曳，空气中隐约有血腥气。\n"
        "地上一柄断刀，刀柄刻着一个血红的「杀」字。\n"
        "直觉告诉你：今夜，这条巷子不太平。";
    world["alley"].exits["east"] = "square";

    // ===================== 玩家状态 =====================
    std::string player_location = "square";
    std::string command;

    // ===================== 开场白 =====================
    std::cout << "========================================" << std::endl;
    std::cout << "          《 江 湖 初 遇 》" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    std::cout << world[player_location].description << std::endl;
    std::cout << std::endl;
    std::cout << "【你的位置】：" << player_location << std::endl;
    std::cout << "【可去往】  ：";

    // 用迭代器遍历出口（兼容 Dev-C++ 老版本编译器）
    bool first = true;
    std::map<std::string, std::string>::iterator it;
    for (it = world[player_location].exits.begin(); it != world[player_location].exits.end(); ++it) {
        if (!first) std::cout << "、";
        std::cout << it->first << " -> " << it->second;
        first = false;
    }
    std::cout << std::endl;
    std::cout << std::endl;

    // ===================== 一问一答 =====================
    std::cout << "请输入指令（输入 /quit 退出）：";
    std::cout.flush();
    std::getline(std::cin, command);
    std::cout << std::endl;

    if (command == "/quit") {
        std::cout << "你退出了江湖..." << std::endl;
    } else {
        std::cout << "江湖中暂无此指令，少侠再想想？" << std::endl;
    }

    system("pause");
    return 0;
}
