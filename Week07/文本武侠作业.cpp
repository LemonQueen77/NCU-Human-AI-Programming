#include <iostream>
#include <map>
#include <string>
#include <vector>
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

// 去掉字符串首尾的空格
string trim(const string &s) {
    size_t start = 0;
    size_t end = s.size();
    while (start < end && s[start] == ' ') {
        start++;
    }
    while (end > start && s[end - 1] == ' ') {
        end--;
    }
    return s.substr(start, end - start);
}

// 去除【】用于模糊匹配（同时兼容 GBK / UTF-8 / 半角方括号）
string stripBrackets(const string &s) {
    string res = "";
    for (size_t i = 0; i < s.size(); ) {
        unsigned char c  = (unsigned char)s[i];
        unsigned char c1 = (i + 1 < s.size()) ? (unsigned char)s[i + 1] : 0;
        unsigned char c2 = (i + 2 < s.size()) ? (unsigned char)s[i + 2] : 0;

        // GBK 编码：【 = A1 BE，】 = A1 BF（注意 A1 A3 是句号，不能误删）
        if (c == 0xA1 && (c1 == 0xBE || c1 == 0xBF)) {
            i += 2;
            continue;
        }
        // UTF-8 编码：【 = E3 80 90，】 = E3 80 91
        if (c == 0xE3 && c1 == 0x80 && (c2 == 0x90 || c2 == 0x91)) {
            i += 3;
            continue;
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

// 在物品列表中查找：精确匹配 -> 包含匹配 -> 去括号后匹配，返回下标；找不到返回 -1
int findItem(const vector<string> &items, const string &name) {
    if (name.empty()) {
        return -1;
    }

    // 1. 精确匹配
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i] == name) {
            return (int)i;
        }
    }

    // 2. 包含匹配
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i].find(name) != string::npos) {
            return (int)i;
        }
    }

    // 3. 去【】后匹配
    string inputNorm = stripBrackets(name);
    if (!inputNorm.empty()) {
        for (size_t i = 0; i < items.size(); i++) {
            string itemNorm = stripBrackets(items[i]);
            if (itemNorm == inputNorm || itemNorm.find(inputNorm) != string::npos) {
                return (int)i;
            }
        }
    }
    return -1;
}

// 显示地点信息：场景描述 + 物品 + 出口，供 /look 与移动后共用
void showRoom(const string &roomId) {
    cout << endl << world[roomId].description << endl;

    const vector<string> &itemList = world[roomId].items;
    if (!itemList.empty()) {
        for (size_t i = 0; i < itemList.size(); i++) {
            cout << "你在这里看见了：" << itemList[i] << "。" << endl;
        }
    }

    const map<string, string> &exitMap = world[roomId].exits;
    if (!exitMap.empty()) {
        for (map<string, string>::const_iterator it = exitMap.begin(); it != exitMap.end(); ++it) {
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

// 显示帮助信息
void showHelp() {
    cout << endl;
    cout << "========== 可用指令 ==========" << endl;
    cout << "look 或 /look          观察当前场景" << endl;
    cout << "go 方向 或 /go 方向    移动到其他场景（north / east / south / west）" << endl;
    cout << "/take 物品名           拾取当前场景的物品" << endl;
    cout << "/inventory 或 /i       查看背包" << endl;
    cout << "/drop 物品名           把背包里的物品放回当前场景" << endl;
    cout << "/help                  显示本帮助" << endl;
    cout << "/quit                  退出游戏" << endl;
    cout << "==============================" << endl;
    cout << endl;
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
        cout << "请输入指令（look /go 方向 /take 物品名 /inventory /drop 物品名 /help /quit）：";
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
            showRoom(player_location);
        }
        // ---------- 查看背包 ----------
        else if (command == "/inventory" || command == "/i") {
            cout << endl;
            if (inventory.empty()) {
                cout << "你的背包还是空的。" << endl;
            } else {
                cout << "你当前的背包：" << endl;
                for (size_t i = 0; i < inventory.size(); i++) {
                    cout << "第 " << (i + 1) << " 项：" << inventory[i] << endl;
                }
            }
            cout << endl;
        }
        // ---------- 帮助指令 ----------
        else if (command == "/help" || command == "help") {
            showHelp();
        }
        // ---------- 拾取物品：/take ----------
        else if (command.size() >= 6 && command.substr(0, 6) == "/take ") {
            string itemName = trim(command.substr(6));
            if (itemName.empty()) {
                cout << endl << "找不到这个物品。" << endl << endl;
                continue;
            }

            vector<string> &roomItems = world[player_location].items;
            int index = findItem(roomItems, itemName);
            if (index >= 0) {
                inventory.push_back(roomItems[index]);
                cout << endl << "你把 " << roomItems[index] << " 放进了背包。" << endl << endl;
                roomItems.erase(roomItems.begin() + index);
            } else {
                cout << endl << "找不到这个物品。" << endl << endl;
            }
        }
        // ---------- 丢弃物品：/drop（/take 的逆向） ----------
        else if (command.size() >= 6 && command.substr(0, 6) == "/drop ") {
            string itemName = trim(command.substr(6));
            if (itemName.empty()) {
                cout << endl << "你背包里没有这个东西。" << endl << endl;
                continue;
            }

            int index = findItem(inventory, itemName);
            if (index >= 0) {
                world[player_location].items.push_back(inventory[index]);
                cout << endl << "你把 " << inventory[index] << " 放在了这里。" << endl << endl;
                inventory.erase(inventory.begin() + index);
            } else {
                cout << endl << "你背包里没有这个东西。" << endl << endl;
            }
        }
        // ---------- 提示 go ----------
        else if (command == "go" || command == "/go") {
            cout << endl << "请指明方向：go north 或 /go north" << endl << endl;
        }
        // ---------- go 与 /go 合并后的移动指令 ----------
        else if (command.substr(0, 3) == "go " || command.substr(0, 4) == "/go ") {
            size_t prefixLen = (command.substr(0, 3) == "go ") ? 3 : 4;
            string direction = trim(command.substr(prefixLen));

            if (direction.empty()) {
                cout << endl << "请指明方向：go north 或 /go north" << endl << endl;
            } else if (world[player_location].exits.find(direction) != world[player_location].exits.end()) {
                player_location = world[player_location].exits[direction];
                cout << endl << "你朝 " << direction << " 走了过去..." << endl;
                showRoom(player_location);
            } else {
                cout << endl << "你不能往那个方向走。" << endl << endl;
            }
        }
        // ---------- 无效指令 ----------
        else {
            cout << endl << "无效指令！输入 /help 查看可用指令。" << endl << endl;
        }
    }

    return 0;
}

