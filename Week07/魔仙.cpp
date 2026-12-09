#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

// ============================================================
// 全局状态（状态前置）
// ============================================================
struct Location {
    string description;              // 场景描述
    map<string, string> exits;       // 出口：方向 -> 目标地点ID
    vector<string> items;            // 实体列表
};

// 世界容器：地点ID -> 地点数据
map<string, Location> world;

// 玩家游标：当前位置
string player_location = "hall";


// ============================================================
// 主程序：基于事件轮询的常驻服务
// ============================================================
int main() {
    // ==================== 地点一：魔仙大厅（出生点） ====================
    world["hall"].description =
        "【魔仙大厅】\n"
        "这里是芭比魔仙世界的心脏——一座由水晶穹顶笼罩的巨大圆形大厅。\n"
        "五彩斑斓的魔法水晶从穹顶垂落，在地板上洒下流光溢彩的光芒。\n"
        "精美的花纹地砖上绘制着历代魔仙的徽章，空中还飘舞着细小的萤火般魔法粒子。\n"
        "你是新晋魔仙，今天将从这里开启属于自己的魔仙之旅。";
    world["hall"].exits["north"] = "studyroom";
    world["hall"].exits["east"]  = "fairy_garden";
    world["hall"].exits["west"]  = "transformation_platform";
    world["hall"].items.push_back("发光的水晶吊灯");
    world["hall"].items.push_back("历代魔仙徽章");
    world["hall"].items.push_back("悬浮的魔法粒子");

    // ==================== 地点二：魔法书房 ====================
    world["studyroom"].description =
        "【魔法书房】\n"
        "书架一直延伸到穹顶，摆满了泛黄的古籍、魔法卷轴以及禁忌咒语书。\n"
        "房间中央是一张由月光石打造的圆桌，桌上摊开着一本自动翻页的《初级魔法入门》。\n"
        "温暖的烛火在空中自行燃烧，时不时有一本书从书架上飞下来，迫不及待地想要教会你新的咒语。\n"
        "这里弥漫着墨水、香草与星尘混合的奇妙气息。";
    world["studyroom"].exits["south"] = "hall";
    world["studyroom"].items.push_back("《初级魔法入门》");
    world["studyroom"].items.push_back("月光石圆桌");
    world["studyroom"].items.push_back("自动燃烧的烛火");

    // ==================== 地点三：精灵花园 ====================
    world["fairy_garden"].description =
        "【精灵花园】\n"
        "一片永远沐浴在晨曦中的魔法花园，四季的花朵在此同时绽放！\n"
        "铃兰、玫瑰、薰衣草与晶化水晶花交织在一起，随着你的靠近会发出悦耳的叮铃声。\n"
        "蝴蝶状的光精灵们正围绕着花丛嬉戏，它们好奇地打量着这位新来的魔仙。\n"
        "花园深处，一口由珍珠贝壳雕琢而成的许愿池正散发着温柔的治愈魔力。";
    world["fairy_garden"].exits["west"] = "hall";
    world["fairy_garden"].exits["north"] = "crystal_lake";
    world["fairy_garden"].items.push_back("晶化水晶花");
    world["fairy_garden"].items.push_back("光精灵");
    world["fairy_garden"].items.push_back("珍珠贝壳许愿池");

    // ==================== 地点四：变身平台 ====================
    world["transformation_platform"].description =
        "【变身平台】\n"
        "一座悬浮于大厅边缘的圆形魔法平台，平台边缘环绕着八颗巨大的心形水晶。\n"
        "当魔仙心中充满勇气与善意时，这里的水晶便会开始共鸣，绽放出耀眼的粉金色光芒。\n"
        "传说每一位真正的魔仙，都将在这里完成属于自己的首次华丽变身。\n"
        "此刻，平台正静静地等待着你，准备为你的魔仙之力注入光辉。";
    world["transformation_platform"].exits["east"] = "hall";
    world["transformation_platform"].items.push_back("八颗心形水晶");
    world["transformation_platform"].items.push_back("粉金色魔法光环");

    // ==================== 地点五：水晶湖畔 ====================
    world["crystal_lake"].description =
        "【水晶湖畔】\n"
        "一片宁静而神秘的湖泊，湖水如镜般澄澈，倒映着星空般的夜色，即使此处正值白昼也依旧如此。\n"
        "湖底遍布着未经雕琢的巨型水晶，在阳光下折射出千万道七彩光束，在水面上翩跹起舞。\n"
        "湖边生长着月光草，在微风中轻轻摇曳，散发出能净化心灵的微弱荧光。\n"
        "偶尔，湖面会泛起涟漪，似乎是水中的水晶精灵在向你致以欢迎。";
    world["crystal_lake"].exits["south"] = "fairy_garden";
    world["crystal_lake"].items.push_back("湖底巨型水晶");
    world["crystal_lake"].items.push_back("月光草");
    world["crystal_lake"].items.push_back("水晶精灵");

    // ==================== 开场白 ====================
    cout << "==================================================" << endl;
    cout << "                ? 魔仙世界：光之旅程 ?                " << endl;
    cout << "==================================================" << endl;
    cout << endl;
    cout << world[player_location].description << endl;
    cout << endl;
    cout << "==================================================" << endl;
    cout << "                【你的冒险，才刚刚开始】                " << endl;
    cout << "==================================================" << endl;
    cout << endl;

    // ==================== 常驻轮询引擎 ====================
    string command;
    while (true) {
        cout << "请输入指令（look、/look、go 方向、/go 方向、/quit）：";
        cout.flush();
        getline(cin, command);

        // 清理 Windows 回车符
        if (!command.empty() && command[command.size() - 1] == '\r') {
            command.erase(command.size() - 1);
        }
        if (!command.empty() && command[command.size() - 1] == '\n') {
            command.erase(command.size() - 1);
        }

        // ---------- 退出屏障 ----------
        if (command == "/quit") {
            cout << endl << "你退出了魔仙堡..." << endl;
            break;
        }
        // ---------- 观察指令 ----------
        else if (command == "/look" || command == "look") {
            cout << endl << world[player_location].description << endl;

            // 侦测当前地点是否存有实体列表
            if (!world[player_location].items.empty()) {
                for (size_t i = 0; i < world[player_location].items.size(); ++i) {
                    cout << "你在这里看到了：【" << world[player_location].items[i] << "】" << endl;
                }
            }
            cout << endl;
        }
        // ---------- 仅输入 go ----------
        else if (command == "go" || command == "/go") {
            cout << endl << "请指定方向，例如：go north 或 /go north" << endl;
            cout << endl;
        }
        // ---------- go 方向 ----------
        else if (command.size() >= 3 && command.substr(0, 3) == "go ") {
            string direction = command.substr(3);
            while (!direction.empty() && direction[0] == ' ') {
                direction.erase(direction.begin());
            }
            while (!direction.empty() && direction[direction.size() - 1] == ' ') {
                direction.erase(direction.size() - 1);
            }

            if (world[player_location].exits.find(direction) != world[player_location].exits.end()) {
                player_location = world[player_location].exits[direction];
                cout << endl << "你朝 " << direction << " 方向走去..." << endl;
                cout << endl << world[player_location].description << endl;
                cout << endl;
            }
            else {
                cout << endl << "你不能往那个方向走。" << endl;
                cout << endl;
            }
        }
        // ---------- /go 方向 ----------
        else if (command.size() >= 4 && command.substr(0, 4) == "/go ") {
            string direction = command.substr(4);
            while (!direction.empty() && direction[0] == ' ') {
                direction.erase(direction.begin());
            }
            while (!direction.empty() && direction[direction.size() - 1] == ' ') {
                direction.erase(direction.size() - 1);
            }

            if (world[player_location].exits.find(direction) != world[player_location].exits.end()) {
                player_location = world[player_location].exits[direction];
                cout << endl << "你朝 " << direction << " 方向走去..." << endl;
                cout << endl << world[player_location].description << endl;
                cout << endl;
            }
            else {
                cout << endl << "你不能往那个方向走。" << endl;
                cout << endl;
            }
        }
        // ---------- 非法指令 ----------
        else {
            cout << endl << "无效的指令！" << endl;
            cout << endl;
        }
    }

    system("pause");
    return 0;
}

