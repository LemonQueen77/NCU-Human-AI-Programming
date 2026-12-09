#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <cstdlib>
#include <cstddef>

using namespace std;

// ============================================================
// 全局状态与状态前置：
// ============================================================
struct Location {
    string description;              // 场景描述
    map<string, string> exits;       // 出口：方向 -> 目标地点ID
    vector<string> items;            // 实物列表
};

// 全局世界：地点ID -> 地点信息
map<string, Location> world;

// 玩家坐标：当前地点
string player_location = "hall";

// 玩家背包
vector<string> inventory;

// 去除【】用于模糊匹配
string stripBrackets(const string &s) {
    string res = "";
    for (size_t i = 0; i < s.size(); ) {
        unsigned char c = (unsigned char)s[i];
        if (c == 0xA1) {
            // 尝试跳过全角【 】（常用UTF-8：A1 90 【，A1 91 】）
            if (i + 1 < s.size() && (unsigned char)s[i + 1] == 0x90) {
                i += 2;
                continue;
            }
            if (i + 1 < s.size() && (unsigned char)s[i + 1] == 0x91) {
                i += 2;
                continue;
            }
        }
        // 兼容部分环境直接用 [ ]
        if (s[i] == '[' || s[i] == ']') {
            i++;
            continue;
        }
        res += s[i];
        i++;
    }
    return res;
}

// ============================================================
// 主函数：基础事件与查询的驻留循环
// ============================================================
int main() {
    // ==================== 地点一：魔仙大殿（起始地点） ====================
    world["hall"].description =
        "【魔仙大殿】\n"
        "这里是前往魔法大陆的中枢——一座由水晶穹顶覆盖的巨大的圆形殿堂。\n"
        "顶棚镶嵌的魔法水晶将柔和的光芒洒下，在地板上流转出细腻的光纹。\n"
        "殿堂四壁绘有古老的魔法壁画，诉说着魔仙一族的起源，偶尔有细小的荧光魔尘飘落其中。\n"
        "你刚踏入魔仙境，将在此开启属于自己的魔仙之旅。";
    world["hall"].exits["north"] = "studyroom";
    world["hall"].exits["east"]  = "fairy_garden";
    world["hall"].exits["west"]  = "transformation_platform";
    world["hall"].items.push_back("【古老水晶吊灯】");
    world["hall"].items.push_back("【魔仙族徽章】");
    world["hall"].items.push_back("【微弱魔法结晶】");

    // ==================== 地点二：魔仙书房 ====================
    world["studyroom"].description =
        "【魔仙书房】\n"
        "高耸的书架直抵穹顶，摆满了泛黄的古籍、魔法典籍以及无数的羊皮卷轴。\n"
        "房间中央是一张用暗色花岗岩雕成的圆桌，桌上摊开着一本半阖的《初级魔法导论》。\n"
        "暖炉里的火焰安静地燃烧着，时不时发出一小串噼啪声，为这间书房增添了几分温暖。\n"
        "空气中弥漫着陈旧的纸张、墨水与魔法微光的气息。";
    world["studyroom"].exits["south"] = "hall";
    world["studyroom"].items.push_back("【《初级魔法导论》】");
    world["studyroom"].items.push_back("【花岗岩圆桌】");
    world["studyroom"].items.push_back("【常燃的暖炉】");

    // ==================== 地点三：精灵花园 ====================
    world["fairy_garden"].description =
        "【精灵花园】\n"
        "一片远离殿堂喧嚣的魔法花园，四季的花卉在此同时绽放。\n"
        "月光兰、夜明草与水晶玫瑰交织成一片绚丽的花海，在月光下会泛出梦幻般的微光。\n"
        "半透明的光精灵们在花丛间穿梭嬉戏，偶尔好奇地打量着闯入此地的年轻魔仙。\n"
        "花园深处有一座由贝壳与珍珠雕琢而成的小型许愿池，池水中正闪烁着细小的魔法星光。";
    world["fairy_garden"].exits["west"] = "hall";
    world["fairy_garden"].exits["north"] = "crystal_lake";
    world["fairy_garden"].items.push_back("【月光兰花】");
    world["fairy_garden"].items.push_back("【光精灵】");
    world["fairy_garden"].items.push_back("【贝壳珍珠许愿池】");

    // ==================== 地点四：转化平台 ====================
    world["transformation_platform"].description =
        "【转化平台】\n"
        "一座建在悬崖边缘的圆形魔法平台，平台边缘环绕着八根巨大的水晶立柱。\n"
        "每当有魔仙在此感应魔法时，立柱便会开始共鸣，迸射出耀眼的七彩光芒。\n"
        "传说每一位成为魔仙之人，都将在此处觉醒属于自己的魔法属性，完成初次转化。\n"
        "此刻，平台静静地等待着你，准备为你注入最初的魔仙之力。";
    world["transformation_platform"].exits["east"] = "hall";
    world["transformation_platform"].items.push_back("【共鸣水晶柱】");
    world["transformation_platform"].items.push_back("【七彩魔法光环】");

    // ==================== 地点五：水晶湖畔 ====================
    world["crystal_lake"].description =
        "【水晶湖畔】\n"
        "一片被群山环抱的湖泊，湖水如镜般澄澈，倒映着星空与山色。\n"
        "湖底铺满未经雕琢的水晶碎石，在阳光照耀下折射出千变万化的彩虹光。\n"
        "岸边生长着银色的芦苇，微风拂过时会发出轻柔的沙沙声，像是在低声吟唱古老的歌谣。\n"
        "偶尔有水光自湖中浮起，似乎正热情地欢迎远道而来的客人。";
    world["crystal_lake"].exits["south"] = "fairy_garden";
    world["crystal_lake"].items.push_back("【湖底水晶碎石】");
    world["crystal_lake"].items.push_back("【银色芦苇】");
    world["crystal_lake"].items.push_back("【湖中水光】");

    // ==================== 游戏开场 ====================
    cout << "==================================================" << endl;
    cout << "                《魔仙世界：魔之初旅》                " << endl;
    cout << "==================================================" << endl;
    cout << endl;
    cout << world[player_location].description << endl;
    cout << endl;
    cout << "==================================================" << endl;
    cout << "                  冒险拉开帷幕，刚刚开始                " << endl;
    cout << "==================================================" << endl;
    cout << endl;

    // ==================== 常驻查询循环 ====================
    string command;
    while (true) {
        cout << "请输入指令（look /go 方向 /take 物品名 /quit）：";
        cout.flush();
        getline(cin, command);

        // 处理 Windows 回车
        if (!command.empty() && command[command.size() - 1] == '\r') {
            command.erase(command.size() - 1);
        }
        if (!command.empty() && command[command.size() - 1] == '\n') {
            command.erase(command.size() - 1);
        }

        // ---------- 退出指令 ----------
        if (command == "/quit") {
            cout << endl << "你退出了魔仙境..." << endl;
            break;
        }
        // ---------- 观察指令 ----------
        else if (command == "/look" || command == "look") {
            // 打印当前场景描述
            cout << endl << world[player_location].description << endl;

            // 用 for 循环遍历当前场景的 items 列表
            if (!world[player_location].items.empty()) {
                vector<string> &itemList = world[player_location].items;
                for (int i = 0; i < (int)itemList.size(); i++) {
                    cout << "你在这里看见了：" << itemList[i] << "。" << endl;
                }
            }

            // 数据解包：提取当前游标映射的 exits 集合
            if (!world[player_location].exits.empty()) {
                map<string, string> &exitMap = world[player_location].exits;
                // 视图渲染：构建 for 循环遍历该路由字典，将可用出口标准化打印
                for (map<string, string>::iterator it = exitMap.begin(); it != exitMap.end(); ++it) {
                    string direction = it->first;
                    string targetId = it->second;
                    string targetName = targetId;
                    if (world.find(targetId) != world.end()) {
                        string desc = world[targetId].description;
                        size_t newlinePos = desc.find('\n');
                        if (newlinePos != string::npos) {
                            targetName = desc.substr(0, newlinePos);
                        } else if (!desc.empty()) {
                            targetName = desc;
                        }
                    }
                    cout << "此地出口：" << direction << "(" << targetName << ")" << endl;
                }
            }
            cout << endl;
        }
        // ---------- 拾取物品：/take ----------
        else if (command.size() >= 6 && command.substr(0, 6) == "/take ") {
            // 切分出玩家输入的物品名称
            string itemName = command.substr(6);
            // 去除前后空格
            while (!itemName.empty() && itemName[0] == ' ') {
                itemName.erase(itemName.begin());
            }
            while (!itemName.empty() && itemName[itemName.size() - 1] == ' ') {
                itemName.erase(itemName.size() - 1);
            }

            if (itemName.empty()) {
                cout << endl << "找不到这个物品。" << endl << endl;
                continue;
            }

            // 去当前场景的 items 列表里检查一下物品在不在
            vector<string> &roomItems = world[player_location].items;
            bool found = false;
            size_t foundIndex = 0;

            // 1. 精确匹配
            for (size_t i = 0; i < roomItems.size(); i++) {
                if (roomItems[i] == itemName) {
                    found = true;
                    foundIndex = i;
                    break;
                }
            }

            // 2. 包含匹配
            if (!found) {
                for (size_t i = 0; i < roomItems.size(); i++) {
                    if (roomItems[i].find(itemName) != string::npos) {
                        found = true;
                        foundIndex = i;
                        break;
                    }
                }
            }

            // 3. 去掉【】后匹配
            if (!found) {
                string inputNorm = stripBrackets(itemName);
                for (size_t i = 0; i < roomItems.size(); i++) {
                    string roomNorm = stripBrackets(roomItems[i]);
                    if (roomNorm == inputNorm) {
                        found = true;
                        foundIndex = i;
                        break;
                    }
                    if (!inputNorm.empty() && roomNorm.find(inputNorm) != string::npos) {
                        found = true;
                        foundIndex = i;
                        break;
                    }
                }
            }

            if (found) {
                // 如果在，把它从房间列表里删掉，加到刚才的背包列表里
                inventory.push_back(roomItems[foundIndex]);
                cout << endl << "你把 " << roomItems[foundIndex] << " 放进了背包。" << endl;
                roomItems.erase(roomItems.begin() + foundIndex);
                cout << endl;
            } else {
                // 如果不在，告诉玩家找不到
                cout << endl << "找不到这个物品。" << endl << endl;
            }
        }
        // ---------- 提示 go ----------
        else if (command == "go" || command == "/go") {
            cout << endl << "请指明方向：go north 或 /go north" << endl;
            cout << endl;
        }
        // ---------- go 指令 ----------
        else if (command.size() >= 3 && command.substr(0, 3) == "go ") {
            string direction = command.substr(3);
            while (!direction.empty() && direction[0] == ' ') direction.erase(direction.begin());
            while (!direction.empty() && direction[direction.size() - 1] == ' ') direction.erase(direction.size() - 1);

            if (world[player_location].exits.find(direction) != world[player_location].exits.end()) {
                player_location = world[player_location].exits[direction];
                cout << endl << "你朝 " << direction << " 走了过去..." << endl;
                cout << endl << world[player_location].description << endl;
                cout << endl;
            } else {
                cout << endl << "你不能往那个方向走。" << endl;
                cout << endl;
            }
        }
        // ---------- /go 指令 ----------
        else if (command.size() >= 4 && command.substr(0, 4) == "/go ") {
            string direction = command.substr(4);
            while (!direction.empty() && direction[0] == ' ') direction.erase(direction.begin());
            while (!direction.empty() && direction[direction.size() - 1] == ' ') direction.erase(direction.size() - 1);

            if (world[player_location].exits.find(direction) != world[player_location].exits.end()) {
                player_location = world[player_location].exits[direction];
                cout << endl << "你朝 " << direction << " 走了过去..." << endl;
                cout << endl << world[player_location].description << endl;
                cout << endl;
            } else {
                cout << endl << "你不能往那个方向走。" << endl;
                cout << endl;
            }
        }
        // ---------- 无效指令 ----------
        else {
            cout << endl << "无效指令！" << endl;
            cout << endl;
        }
    }

    system("pause");
    return 0;
}

