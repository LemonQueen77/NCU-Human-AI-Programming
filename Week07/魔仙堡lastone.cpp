#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <cstdlib>
#include <cstddef>

using namespace std;

// ============================================================
// 全局状态
// ============================================================

struct Location {
    string description;        // 场景描述
    map<string, string> exits; // 出口：方向 -> 地点ID
    vector<string> items;      // 场景物品
};

map<string, Location> world;
string player_location = "hall";

// 玩家状态
vector<string> player_inventory;
bool godmode_enabled = false;

// ============================================================
// 工具函数
// ============================================================

// 去除首尾空格、制表符、回车
string trim(const string &s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last  = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

// 判断物品是否在当前房间
bool has_item_in_room(const string &itemName) {
    vector<string> &lst = world[player_location].items;
    for (size_t i = 0; i < lst.size(); ++i) {
        if (lst[i] == itemName) return true;
    }
    return false;
}

// 从当前房间移除物品
bool remove_item_from_room(const string &itemName) {
    vector<string> &lst = world[player_location].items;
    for (size_t i = 0; i < lst.size(); ++i) {
        if (lst[i] == itemName) {
            lst.erase(lst.begin() + i);
            return true;
        }
    }
    return false;
}

// 判断物品是否在背包
bool has_item_in_inv(const string &itemName) {
    for (size_t i = 0; i < player_inventory.size(); ++i) {
        if (player_inventory[i] == itemName) return true;
    }
    return false;
}

// 从背包移除物品
bool remove_item_from_inv(const string &itemName) {
    for (size_t i = 0; i < player_inventory.size(); ++i) {
        if (player_inventory[i] == itemName) {
            player_inventory.erase(player_inventory.begin() + i);
            return true;
        }
    }
    return false;
}

int main() {
    // ==================== 地点初始化（沿用原版） ====================
    
    // 魔仙大厅
    world["hall"].description =
        "【魔仙大厅】\n"
        "这里是芭比魔仙世界的心脏——一座由水晶穹顶笼罩的巨大圆形大厅。\n"
        "五彩斑斓的魔法水晶从穹顶垂落，在地板上洒下流光溢彩的光芒。\n"
        "精美的花纹地砖上绘制着历代魔仙的徽章，空中还飘舞着细小萤火般魔法粒子。\n"
        "你是新晋魔仙，今天将从这里开启属于自己的魔仙之旅。";
    world["hall"].exits["north"] = "studyroom";
    world["hall"].exits["east"]  = "fairy_garden";
    world["hall"].exits["west"]  = "transformation_platform";
    world["hall"].items.push_back("发光的水晶吊灯");
    world["hall"].items.push_back("历代魔仙徽章");
    world["hall"].items.push_back("悬浮的魔法粒子");

    // 魔法书房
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

    // 精灵花园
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

    // 变身平台
    world["transformation_platform"].description =
        "【变身平台】\n"
        "一座悬浮于大厅边缘的圆形魔法平台，平台边缘环绕着八颗巨大的心形水晶。\n"
        "当魔仙心中充满勇气与善意时，这里的水晶便会开始共鸣，绽放出耀眼的粉金色光芒。\n"
        "传说每一位真正的魔仙，都将在这里完成属于自己的首次华丽变身。\n"
        "此刻，平台正静静地等待着你，准备为你的魔仙之力注入光辉。";
    world["transformation_platform"].exits["east"] = "hall";
    world["transformation_platform"].items.push_back("八颗心形水晶");
    world["transformation_platform"].items.push_back("粉金色魔法光环");

    // 水晶湖畔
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
    cout << "                ★ 魔仙世界：光之旅程 ★                " << endl;
    cout << "==================================================" << endl;
    cout << endl;
    cout << world[player_location].description << endl;
    cout << endl;
    cout << "【提示】输入 help 查看全部可用指令" << endl;
    cout << "==================================================" << endl;
    cout << endl;

    // ==================== 主循环 ====================
    string command;
    while (true) {
        cout << "[" << player_location << "] > ";
        cout.flush();
        getline(cin, command);
        command = trim(command);
        if (command.empty()) continue;

        // 退出
        if (command == "/quit" || command == "quit" || command == "exit") {
            cout << endl << "你合上魔杖，离开了魔仙世界..." << endl;
            cout << "再见，光之魔仙。" << endl << endl;
            break;
        }

        // 帮助
        else if (command == "help" || command == "/help" || command == "?") {
            cout << endl << "【指令列表】" << endl;
            cout << "  移动： go <方向> / north / south / east / west" << endl;
            cout << "  观察： look / /look" << endl;
            cout << "  状态： status / me" << endl;
            cout << "  背包： inventory / inv / i" << endl;
            cout << "  拿取： take <物品> | get <物品> | pickup <物品>" << endl;
            cout << "  丢弃： drop <物品>" << endl;
            cout << "  查看： examine <物品>" << endl;
            cout << "  交谈： talk [对象]" << endl;
            cout << "  询问： ask <对象> <话题>" << endl;
            cout << "  表情： emote <动作描述>" << endl;
            cout << "  施法： cast <咒语>" << endl;
            cout << "  开挂： godmode（切换开关）" << endl;
            cout << "  退出： quit / /quit / exit" << endl;
            cout << endl;
            continue;
        }

        // 状态
        else if (command == "status" || command == "me") {
            cout << endl << "【魔仙状态】" << endl;
            cout << "  当前地点：" << player_location << endl;
            if (godmode_enabled)
                cout << "  GODMODE：ON（星光加持）" << endl;
            else
                cout << "  GODMODE：OFF" << endl;
            cout << "  背包物品数量：" << player_inventory.size() << endl;
            if (player_inventory.empty()) {
                cout << "  背包：空" << endl;
            } else {
                cout << "  背包：" << endl;
                for (size_t i = 0; i < player_inventory.size(); ++i) {
                    cout << "    - " << player_inventory[i] << endl;
                }
            }
            cout << endl;
            continue;
        }

        // 背包
        else if (command == "inventory" || command == "inv" || command == "i") {
            cout << endl << "【魔仙背包】" << endl;
            if (player_inventory.empty()) {
                cout << "  你的背包空空如也..." << endl;
            } else {
                for (size_t i = 0; i < player_inventory.size(); ++i) {
                    cout << "  [" << (i + 1) << "] " << player_inventory[i] << endl;
                }
            }
            cout << endl;
            continue;
        }

        // godmode 切换
        else if (command == "godmode") {
            godmode_enabled = !godmode_enabled;
            if (godmode_enabled) {
                cout << endl << "【星轨共鸣】" << endl;
                cout << "  水晶穹顶骤然绽放，星光汇聚于你身！" << endl;
                cout << "  你已进入 GODMODE：光之主宰状态。" << endl;
            } else {
                cout << endl << "星光渐渐收束。" << endl;
                cout << "  你重新回归新晋魔仙的姿态。" << endl;
            }
            cout << endl;
            continue;
        }

        // look
        else if (command == "look" || command == "/look") {
            cout << endl << world[player_location].description << endl;
            if (!world[player_location].items.empty()) {
                cout << endl << "【此地可见】" << endl;
                for (size_t i = 0; i < world[player_location].items.size(); ++i) {
                    cout << "  - " << world[player_location].items[i] << endl;
                }
            } else {
                cout << endl << "这里似乎没有什么能拿起的东西。" << endl;
            }
            cout << endl;
            continue;
        }

        // go
        else if (command == "go") {
            cout << endl << "请指定方向，例如：go north" << endl << endl;
            continue;
        }
        else if (command.size() >= 3 && command.substr(0, 3) == "go ") {
            string dir = trim(command.substr(3));
            if (world[player_location].exits.find(dir) != world[player_location].exits.end()) {
                player_location = world[player_location].exits[dir];
                cout << endl << "你朝 " << dir << " 方向走去..." << endl << endl;
                cout << world[player_location].description << endl << endl;
                if (!world[player_location].items.empty()) {
                    cout << "【此地可见】" << endl;
                    for (size_t i = 0; i < world[player_location].items.size(); ++i) {
                        cout << "  - " << world[player_location].items[i] << endl;
                    }
                    cout << endl;
                }
            } else {
                cout << endl << "你不能往那个方向走。" << endl << endl;
            }
            continue;
        }
        else if (command.size() >= 4 && command.substr(0, 4) == "/go ") {
            string dir = trim(command.substr(4));
            if (world[player_location].exits.find(dir) != world[player_location].exits.end()) {
                player_location = world[player_location].exits[dir];
                cout << endl << "你朝 " << dir << " 方向走去..." << endl << endl;
                cout << world[player_location].description << endl << endl;
                if (!world[player_location].items.empty()) {
                    cout << "【此地可见】" << endl;
                    for (size_t i = 0; i < world[player_location].items.size(); ++i) {
                        cout << "  - " << world[player_location].items[i] << endl;
                    }
                    cout << endl;
                }
            } else {
                cout << endl << "你不能往那个方向走。" << endl << endl;
            }
            continue;
        }

        // take/get/pickup
        else if (command.compare(0, 5, "take ") == 0 || command.compare(0, 4, "get ") == 0 || command.compare(0, 7, "pickup ") == 0) {
            string itemName;
            if (command.compare(0, 5, "take ") == 0) itemName = trim(command.substr(5));
            else if (command.compare(0, 4, "get ") == 0) itemName = trim(command.substr(4));
            else itemName = trim(command.substr(7));

            if (itemName.empty()) {
                cout << endl << "你要拿起什么？" << endl << endl;
                continue;
            }
            if (has_item_in_room(itemName)) {
                if (remove_item_from_room(itemName)) {
                    player_inventory.push_back(itemName);
                    cout << endl << "你将【" << itemName << "】收进了魔仙背包。" << endl << endl;
                } else {
                    cout << endl << "拿起失败。" << endl << endl;
                }
            } else {
                cout << endl << "这里并没有【" << itemName << "】。" << endl << endl;
            }
            continue;
        }

        // drop
        else if (command.compare(0, 5, "drop ") == 0) {
            string itemName = trim(command.substr(5));
            if (itemName.empty()) {
                cout << endl << "你要丢弃什么？" << endl << endl;
                continue;
            }
            if (has_item_in_inv(itemName)) {
                if (remove_item_from_inv(itemName)) {
                    world[player_location].items.push_back(itemName);
                    cout << endl << "你将【" << itemName << "】轻轻放在了这里。" << endl << endl;
                } else {
                    cout << endl << "丢弃失败。" << endl << endl;
                }
            } else {
                cout << endl << "你的背包里没有【" << itemName << "】。" << endl << endl;
            }
            continue;
        }

        // examine
        else if (command.compare(0, 8, "examine ") == 0) {
            string itemName = trim(command.substr(8));
            if (itemName.empty()) {
                cout << endl << "你想仔细端详什么？" << endl << endl;
                continue;
            }
            if (has_item_in_inv(itemName) || has_item_in_room(itemName)) {
                if (itemName == "《初级魔法入门》") {
                    cout << endl << "【《初级魔法入门》】" << endl;
                    cout << "封皮由星尘羊皮纸制成，扉页上写着：「光源自心，愿你亦成光。」" << endl << endl;
                } else if (itemName == "晶化水晶花") {
                    cout << endl << "【晶化水晶花】" << endl;
                    cout << "花瓣半透明如水晶，轻触会泛起一抹粉金色微光。" << endl << endl;
                } else if (itemName == "光精灵") {
                    cout << endl << "【光精灵】" << endl;
                    cout << "巴掌大小的蝴蝶状生物，周身环绕着暖黄色光芒，正好奇地打量着你。" << endl << endl;
                } else if (itemName == "月光草") {
                    cout << endl << "【月光草】" << endl;
                    cout << "即使在白昼也会泛出荧光，据说有安抚魔力的功效。" << endl << endl;
                } else if (itemName == "湖底巨型水晶") {
                    cout << endl << "【湖底巨型水晶】" << endl;
                    cout << "巨大的棱柱体水晶，内部流转着星云般的光，令人不自觉地心生敬畏。" << endl << endl;
                } else if (itemName == "发光的水晶吊灯") {
                    cout << endl << "【发光的水晶吊灯】" << endl;
                    cout << "悬挂在穹顶的巨型吊灯，水晶本身就是魔法回路般的存在。" << endl << endl;
                } else {
                    cout << endl << "【" << itemName << "】" << endl;
                    cout << "看起来充满魔法气息，却看不出太多具体的用法。" << endl << endl;
                }
            } else {
                cout << endl << "你既没看见也没带着【" << itemName << "】。" << endl << endl;
            }
            continue;
        }

        // talk
        else if (command == "talk" || command.compare(0, 5, "talk ") == 0) {
            string target = "";
            if (command.compare(0, 5, "talk ") == 0) {
                target = trim(command.substr(5));
            }
            cout << endl << "【对话】" << endl;
            if (player_location == "fairy_garden") {
                if (target == "光精灵" || target == "精灵") {
                    cout << "  光精灵：『欢迎来到精灵花园，新晋魔仙！要不要一起在花丛里玩呀~』" << endl;
                } else {
                    cout << "  光精灵们围在你身边叽叽喳喳地说着话，花园里顿时充满了笑声。" << endl;
                }
            } else if (player_location == "studyroom") {
                cout << "  空中的烛火低声说道：『先把《初级魔法入门》读透，基础是最重要的。』" << endl;
            } else if (player_location == "crystal_lake") {
                cout << "  湖面泛起涟漪，隐约传来声音：『镜中映照的，并非外表，乃是你的心。』" << endl;
            } else if (player_location == "transformation_platform") {
                cout << "  八颗心形水晶齐声共鸣：『勇气与善意，才是魔仙最强的力量。』" << endl;
            } else if (player_location == "hall") {
                cout << "  历代魔仙的徽章微微发光，似乎在鼓励你：『去走出属于自己的光之路吧。』" << endl;
            } else {
                cout << "  周围一片宁静，只有细小的魔法粒子在回应着你。" << endl;
            }
            cout << endl;
            continue;
        }

        // ask
        else if (command.compare(0, 4, "ask ") == 0) {
            string rest = trim(command.substr(4));
            if (rest.empty()) {
                cout << endl << "格式：ask <对象> <话题>" << endl << endl;
                continue;
            }
            size_t sp = rest.find(' ');
            string targetAsk = (sp == string::npos) ? rest : trim(rest.substr(0, sp));
            string topic     = (sp == string::npos) ? "一切" : trim(rest.substr(sp + 1));
            cout << endl << "【询问】" << endl;
            if (player_location == "fairy_garden" && (targetAsk == "光精灵" || targetAsk == "精灵")) {
                if (topic.find("魔法") != string::npos) {
                    cout << "  光精灵：『魔法源自心意，想要温暖别人时，它最容易回应你。』" << endl;
                } else if (topic.find("变身") != string::npos) {
                    cout << "  光精灵：『去变身平台吧，只要心中有光，就一定能绽放。』" << endl;
                } else {
                    cout << "  光精灵歪着头笑道：『慢慢去体验就好，每位魔仙的路都不一样~』" << endl;
                }
            } else if (player_location == "studyroom") {
                cout << "  你向书房请教『" << topic << "』，书架上的古籍似乎自动翻到了相关的章节。" << endl;
            } else {
                cout << "  【" << targetAsk << "】对于『" << topic << "』似乎没有什么想说的。" << endl;
            }
            cout << endl;
            continue;
        }

        // emote
        else if (command.compare(0, 6, "emote ") == 0) {
            string act = trim(command.substr(6));
            if (act.empty()) {
                cout << endl << "你想做什么动作？例如：emote 转圈跳舞" << endl << endl;
                continue;
            }
            cout << endl << "* 你 " << act << " *" << endl;
            if (player_location == "fairy_garden") {
                cout << "  光精灵们立刻学着你的样子，花园里响起一片银铃般的笑声。" << endl;
            } else if (player_location == "transformation_platform") {
                cout << "  心形水晶随你的动作轻轻闪烁，似乎十分欣赏这一瞬间。" << endl;
            } else if (player_location == "crystal_lake") {
                cout << "  湖面荡起涟漪，倒映的星空也随之明亮了几分。" << endl;
            } else {
                cout << "  魔法粒子围着你打转，替你见证这一刻。" << endl;
            }
            cout << endl;
            continue;
        }

        // cast
        else if (command.compare(0, 5, "cast ") == 0) {
            string spell = trim(command.substr(5));
            if (spell.empty()) {
                cout << endl << "你想施放什么咒语？例如：cast 星光微闪" << endl << endl;
                continue;
            }
            cout << endl << "【咏唱】『" << spell << "』..." << endl;
            if (godmode_enabled) {
                cout << "  ☆ 星轨应召 ☆" << endl;
                cout << "  璀璨星光自掌心倾泻而出，洒满整个【" << player_location << "】。" << endl;
                cout << "  此地的魔法都在为你低声欢呼。" << endl;
            } else {
                if (player_location == "fairy_garden") {
                    cout << "  一点细小的星光飞向花丛，惹得光精灵们开心地追逐起来。" << endl;
                } else if (player_location == "studyroom") {
                    cout << "  烛火随咒语轻轻摇晃，书页自动翻动，像是在帮你领悟咒理。" << endl;
                } else if (player_location == "crystal_lake") {
                    cout << "  湖面漾起细小涟漪，倒映的星空随之闪耀了一瞬。" << endl;
                } else if (player_location == "transformation_platform") {
                    cout << "  心形水晶微微共鸣，映出你心中最纯粹的那一点光。" << endl;
                } else {
                    cout << "  只有零星魔法粒子应和着你，力量还颇为微弱。" << endl;
                }
            }
            cout << endl;
            continue;
        }

        // 无效指令
        else {
            cout << endl << "无效的指令！输入 help 查看可用动作。" << endl << endl;
            continue;
        }
    }

    system("pause");
    return 0;
}
