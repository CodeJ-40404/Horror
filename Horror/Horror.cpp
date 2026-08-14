#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <windows.h>
#include <conio.h>
#include <random>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <utility>
#include <map>
#include <functional>



namespace fs = std::filesystem;
using namespace std;
using namespace chrono;





// 全局随机生成器
random_device rd;
mt19937 gen(rd());
uniform_int_distribution<> dis(32, 126);
uniform_int_distribution<> colorDis(8, 15);


// 延迟函数
void delay(int ms) {
    this_thread::sleep_for(milliseconds(ms));
}

// 打字机效果
inline void typewriter(const string& text, int ms = 30) {
    for (char c : text) {
        cout << c << flush;
        delay(ms);
    }
    cout << endl;
}



// 设置控制台颜色
void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void resetColor() { setColor(7); }

// 清屏
void clearScreen() { system("cls"); }

// 等待按键
void waitAnyKey() {
    cout << "\n按任意键继续...";
    _getch();
}

// 获取随机字符
char randomChar() {
    return static_cast<char>(dis(gen));
}



void showTheHorrorScene() {
    setColor(12);
    cout << R"(%=====#*****+#+===---==#%#*******+++++++++++++++++++++++++++++++++++++++=============+*:::::::::::::------+:::::::
%:======+#**+++#*=-----=%#*%*+******++++++++++++++++++++++++++++++++++++++++********##*:::::::......----:-=:::::::
%...:======-:::::-------==+#*##*********++++++++++++++++**++++++++++***************#***:::::........----:=-:::::::
%......:-==-:::::-------====*##**************************************************##***+::::.........---::=::::::::
%@@-......:-::::::-------=====##%#*##*********************#************++++++++**+***++::...........--::-=::::::::
%...*@%....:::::::--------=====*######****************#***#***********++++++++*+++**++-............:-:::-+::::::..
%:-.....#%..:::::::--------====++*%#+*##***************#*#****************+***++++**++:.......... .:-:::-=::::....
%:::::-:.%...:::::::--------====+++*%#%##******************************************+++:..........  :::::-::::.....
%:-:::::.#...:@-##:::--------====++++##*##******+*++******++**************#**####*++++..........   :::::-.::......
%-*-:-::.+...:@-:::=%-+++++=====.-===++%*#***+++++++++++++++++++++++++****+*****#*====............ :::::-.:.......
%**+=-:::-....@=+=++%:+=========*-=.::-=+#***+++=======-  -========+++**+==******=....::==:........:::::=.........
%::-=+=--.:...@+++++%:==========#=++:---==+****++++++++====+++++++++**+====******-....--==:........:::::=.........
%::------.-..:@#+++=#:-============+=+++===-*#########**********###%#+===++******+====-===:........:::::-.........
%#####=-- +...@%++++*:-=========*=+*+++++=--=*%%%%%%%%%%%%%%%%%%%%#%+=--=+********+++=====........::::.::.........
%%#*###**.*...#@==+++::==========++#+++++=--=*#%@@@@@@@@@@@@%@@@@@%#*=-=++*********++===--:.......::*#.-..........
%.. ......%...=@==+=-::=========+=++++++%**:-=#%@%%%%%%%%%%%%%%%%%%#+-:-++********+++===-:::......**++.#-.........
%%%%@%%%%*%...-@-===-::========-==+%++++%:=::-+##%%#%%%%%%%%%%%%%%#*=::-=++******++++==+=::::.....***=:+:.........
%...:---==....:@-===:::=======---=++====%:+..--=+%# =-:::.--=- #%+=-=..::-=******====-=+=.:::::..:+++=:*..........
%..............@:===:::======----+%#====%:*..--=+##-:+-==:+-::.#%+===..:--+****#+====-=+=::::::.:.==++.:..........
%..............@.::::::======----=======#:*..--=+##..:-::::=...##+=-=..*=-*****%+========:::::::::+++-............
%..............%##**=::+====-----+**======:..-=+*##--::===+=:-:##*===:.-=-****##+====-===:::::::::::..............
%.................:::::=======-=-+++=====-::.-++*##::--:::::--:##*+==::-=*****##+++==-=-=::::-+::::...............
%.................:::::-****+===++++++===-:::-+**##===-------=-##*++-::-++##***+*+++===--:::-::=:::...............
%.................::::::-=======++++++++=--::-+*##%==--------==##**+-::-+#%%%#%%++++===--:::::::::................
%.................::::::--======++++++++==----*#%%%%###########%%%**---=+*###*##++++===-::::::::::................
%................:::::::--======+++++++++=----@%%%%############%%%%#=--=+***##**++++-==--::::::::::...............
%................:::::::---=====++++++++==--#***********************#:-=++***###++++-==-::::::::::::..............
%................::::::----=====+++++++====**+++++++++++++===++++++++*#=++****#*++++-==-::::::::::::.............:
%................::::::-----=====**++++++#*******++++++++++++++++++****#*+******++++-==-::::::::::::.............:
%...............:::::::------===*#*++++####***************************###%@@@@@#++++-=-=:::::::::::::............:
%..............::::::::------===+**++%#########*******************#########%%%@@++++-=-=::::::--:::::.............
%..............:::::::-------===+#*+####################************************++++-=--::::::--:::::.............
%..............:::::::-------====%%%#######################*********************+++=-=--:::-----:::::.............
%.............::::::::-------==*=###########################*#***#*************%%++=-=:-:::-----:::::::.........:.
%............:::::::::-------=%################################################%%@%=-=::::------::::::::........:.
%...........::::::::::------%%##############*#****************####################%@@@----------:::::::::.......:.
%..........:::::::::::----%%########****#*************************************########@=--------:::::::::.........
%..........:::::::::::--%%###****#*************************************************************-:::::::::::.......
%.........::::::::::::+%%#****#****************************************************************::::::::::::....:..
%........::::::::::::%##*****************************+++*+++*++++*+++**+****+******************::::::::::::::..:..
%........::::::::::%%#*********************+*+****+**+++*+++++++++++++**++*++++*+**+***+*******::::::::::::::::-..
%....::.:::::::::%%%*****************+**+****+**++++++*++++++++++++++++++++**++*++++++*********:::::::::::::::::::
%....::::::::::*%%*********+**+***+**++*+++++++*+++++++++++++++++++++++++++++++++++++++*++++**+%*::::::::::::::.::
%...:::::::::-%%#***********++***+++*++*+++++++++++++++++++++++++++++++++++++++++*+++++++++++**##%-:::::::::::::::
%::::::::::.#%%***+*+***+***+++*++++++++++++++++++++++++++++++++++++++++++=++++++++++++++********%%%::::::::::::::
%::::::::.%%%****++***++*++*+++*++++++++++++++++++++++++++++++++=+++++++=++++++++**+*++***++*+***+#%%*::::::::-:::
%:::::::%%##*****+**++++**++++++++++++++++++++++++++++++++=++++++++=++++++++++++++*+++*++**+***+****%%%:::::::-:::
%:::::+%%%******++++*+*+*+*+++++++++++++++++++++++=++++++++++++++++++++++++++++*++*++++*+**+*****+***#%%%:::::::::
%:::-#%#*******+++++**+++++++++++++++++*++++++++++++++++=+++++++=+++++++++++++++++++++++*++++**++**+***%%%+:::::::
%:.%%##******++++**+*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*+++++++**+*++******#%%%::::::
%%%%%***+*****+++*+*+++*++*+++++++++++++++++++++++++++++++++++++++=+++++++++++*=+++++++++*+=+++*++********%%%#::::
%%%**+******+***+*+*+**++++++++++=+++*+++++++*++++++*++++++++++++++++++++++=+++++++++*+++++++++**++++******#%%%*::
%#********++**++*+++*+**+**++++*+++++++++++++++++*+++++++++++++++=+++*++*+++=+++++++++++++++*+++**+****#*****%%%%:
%*****+*+**++*+*+**++****+**+++*+++++++*++*++*+++++++++*++++++++++++++++++++*+++++++++++*+*+*+*++*+*****+*****#%%%
%****+****+***++*+*+***++++**+++++***++*++*++++++++++++*++*++++++++++*+++++++++++*+*++++++**+*+****++*+***+*****#%)";
	resetColor();
}


// 游戏状态
struct GameState {
    bool isGlitched = false;
    int glitchLevel = 0;
    bool hasFoundClue = false;
    bool hasEscaped = false;
};

GameState gameState;

// 创建游戏文件
void createGameFiles() {
    fs::create_directory("game_data");

    ofstream file1("game_data/医院报告.txt");
    file1 << "【紧急报告】异常实体入侵事件\n";
    file1 << "时间：2025年10月31日 23:47\n";
    file1 << "地点：市立医院住院部\n";
    file1 << "描述：检测到未知能量波动，多名患者出现异常行为\n";
    file1 << "监控画面中出现无法识别的实体形态\n";
    file1 << "建议：立即疏散人员，封锁该区域\n";
    file1.close();

    ofstream file2("game_data/线索.txt");
    file2 << "密码线索：\n";
    file2 << "1. 烫烫烫烫烫？$$%^%$#@$^&^HHGTgT%VT%Vt？？？？Sw/W/W/swdwdeigw68nhw8nx8b7efcitecece\n";
    file2 << "2. 你好你好你好据哦股uedd核对呵呵了了从好车偶乘车破车赔偿金武当派从还额从 从换成额3换成从还9得黑册合成饿出额好粗诶噢此内测i从那城内九财年测产品饿出存储差点\n";
    file2 << "3. 我知道你在这里\n";
    file2.close();

    ofstream file3("game_data/日记.txt");
    file3 << "10月31日\n";
    file3 << "今天医院来了很多奇怪的病人，\n";
    file3 << "他们都说着同样的话：'它来了'\n";
    file3 << "我在值班室发现了这个文件，\n";
    file3 << "密码可能是7319...\n";
    file3.close();
}

// ============ 问卷场景 ============
void questionnaireScene() {
    clearScreen();
    setColor(11);
    typewriter("=== 学生综合问卷调查 ===", 35);
    setColor(7);
    typewriter("\n本次调查共30题，请认真作答。");
    typewriter("(输入1-5的数字)\n");

    vector<string> questions = {
        "你对学校的教学环境满意吗？",
        "你觉得课程安排合理吗？",
        "食堂的饭菜质量如何？",
        "图书馆的藏书是否充足？",
        "你对宿舍条件满意吗？",
        "校园网络速度如何？",
        "体育设施是否完善？",
        "你觉得学费合理吗？",
        "你对学生活动满意吗？",
        "心理咨询服务是否到位？",
        "就业指导有帮助吗？",
        "你对选修课数量满意吗？",
        "实验室设备是否先进？",
        "校园安全状况如何？",
        "你觉得班级规模合适吗？",
        "你对老师的教学水平满意吗？",
        "自习室是否足够？",
        "校园环境是否优美？",
        "你对校园交通满意吗？",
        "超市的商品种类丰富吗？",
        "你对学校管理满意吗？",
        "奖学金制度合理吗？",
        "你觉得课程难度适中吗？",
        "校园文化活动丰富吗？",
        "你对宿舍管理满意吗？",
        "食堂的营业时间合适吗？",
        "你对图书馆的开放时间满意吗？",
        "校园内的网络覆盖如何？",
        "你对学生会的满意度如何？",
        "你最近是否感到异常？"
    };

    vector<int> answers;
    for (int i = 0; i < questions.size(); ++i) {
        // 第15题开始出现异常
        if (i >= 15) {
            gameState.isGlitched = true;
            gameState.glitchLevel = i - 14;
        }

        if (i >= 30) {
            // 第31题全乱码
            setColor(12);
            string glitchedQ;
            for (int j = 0; j < 30; ++j) {
                glitchedQ += randomChar();
            }
            cout << glitchedQ << " ";
            resetColor();
            string dummy;
            cin >> dummy;
            continue;
        }

        if (gameState.isGlitched && i < 30) {
            // 乱码干扰
            setColor(colorDis(gen));
            string displayQ = questions[i];
            for (int j = 0; j < displayQ.length(); ++j) {
                if (rand() % 10 < gameState.glitchLevel * 2) {
                    displayQ[j] = randomChar();
                }
            }
            cout << displayQ << " ";
            resetColor();
        }
        else {
            cout << (i + 1) << ". " << questions[i] << " ";
        }

        int ans;
        cin >> ans;
        answers.push_back(ans);

        // 反馈效果
        if (gameState.isGlitched) {
            setColor(12);
            typewriter("   [系统异常]", 20);
            resetColor();
        }
    }

    // 问卷结束，崩溃
    clearScreen();
    setColor(12);
    typewriter("=== 系统崩溃 ===", 20);
    for (int i = 0; i < 50; ++i) {
        string line;
        for (int j = 0; j < 40; ++j) {
            line += randomChar();
        }
        setColor(colorDis(gen));
        cout << line << endl;
        delay(10);
    }
    resetColor();
    waitAnyKey();
}
// ============ 微信场景 ============
struct WeChatMessage {
    string sender;
    string content;
    bool isSelf;
};

void wechatScene() {
    clearScreen();
    setColor(12);
    typewriter("门打开了...");
    typewriter("你四处查看，发现学校空无一人");
    clearScreen();

    setColor(11);
    cout << "╔══════════════════════════════════════════╗" << endl;
    cout << "║             微 信 界 面                  ║" << endl;
    cout << "╚══════════════════════════════════════════╝" << endl;
    setColor(7);
    typewriter("\n你感到一阵诡异，想问问老师发生了什么。");
    typewriter("你拿出手机，点开了微信...\n");

    // 模拟微信联系人列表
    struct Contact {
        string name;
        string lastMessage;
        int unreadCount;
    };

    vector<Contact> contacts = {
        {"张老师", "同学们，明天记得交作业", 0},
        {"李老师", "收到请回复", 0},
        {"王老师", "实验室今晚关闭", 0},
        {"辅导员", "请大家注意安全", 0},
        {"班长", "有人看到小王吗？", 0},
        {"学生会", "今晚有活动", 0},
        {"MOM", "最近还好吗？", 0},
        {"[未知联系人]", "", 99}  // 神秘联系人
    };

    // 聊天记录存储
    map<string, vector<WeChatMessage>> chatHistory;
    for (const auto& contact : contacts) {
        chatHistory[contact.name] = {};
    }

    // 预设聊天记录
    chatHistory["张老师"] = {
        {"张老师", "同学们，明天记得交作业", false}
    };
    chatHistory["李老师"] = {
        {"李老师", "收到请回复", false}
    };
    chatHistory["王老师"] = {
        {"王老师", "实验室今晚关闭，不要前往", false}
    };
    chatHistory["辅导员"] = {
        {"辅导员", "请大家注意安全，晚间尽量不要外出", false}
    };
    chatHistory["班长"] = {
        {"班长", "你在哪里?", false},
        {"班长", "你手机关机了?", false}
    };
    chatHistory["学生会"] = {
        {"学生会", "今晚7点报告厅有活动，请大家参加", false}
    };
    chatHistory["MOM"] = {
        {"MOM", "最近还好吗？怎么不接电话", false},
        {"MOM", "看到消息回我一下", false}
    };
    chatHistory["[未知联系人]"] = {
        {"[未知联系人]", "我知道你在看", false},
        {"[未知联系人]", "你逃不掉的", false},
        {"[未知联系人]", "它来了", false}
    };

    int selectedContact = -1;
    bool exitWechat = false;
    int glitchCount = 0;

    while (!exitWechat) {
        clearScreen();
        setColor(11);
        cout << "╔══════════════════════════════════════════╗" << endl;
        cout << "║             微 信                        ║" << endl;
        cout << "╠══════════════════════════════════════════╣" << endl;
        setColor(7);

        // 显示联系人列表
        cout << "║  联系人列表                              ║" << endl;
        cout << "╠══════════════════════════════════════════╣" << endl;

        for (int i = 0; i < contacts.size(); ++i) {
            cout << "║  ";
            setColor(14);
            cout << i + 1;
            resetColor();
            cout << ". " << contacts[i].name;

            // 显示未读消息数
            if (contacts[i].unreadCount > 0) {
                setColor(12);
                cout << "  [" << contacts[i].unreadCount << "条未读]";
                resetColor();
            }

            // 显示最后一条消息预览
            if (!chatHistory[contacts[i].name].empty()) {
                auto& msgs = chatHistory[contacts[i].name];
                string preview = msgs.back().content;
                if (preview.length() > 12) {
                    preview = preview.substr(0, 12) + "...";
                }
                cout << "  " << preview;
            }

            cout << string(max(0, 34 - (int)contacts[i].name.length()), ' ') << "" << endl;
        }

        cout << "╠══════════════════════════════════════════╣" << endl;
        cout << "║  0. 退出微信                             ║" << endl;
        cout << "╚══════════════════════════════════════════╝" << endl;

        setColor(7);
        cout << "\n选择联系人 (0-" << contacts.size() << "): ";
        int choice;
        cin >> choice;

        if (choice == 0) {
            exitWechat = true;
            break;
        }

        if (choice < 1 || choice > contacts.size()) {
            continue;
        }

        selectedContact = choice - 1;
        string contactName = contacts[selectedContact].name;

        // 清空未读
        contacts[selectedContact].unreadCount = 0;

        // 进入聊天界面
        bool inChat = true;
        while (inChat) {
            clearScreen();
            setColor(11);
            cout << "╔══════════════════════════════════════════╗" << endl;
            cout << "║  与 " << contactName;
            cout << string(max(0, 30 - (int)contactName.length()), ' ') << "║" << endl;
            cout << "╠══════════════════════════════════════════╣" << endl;
            setColor(7);

            // 显示聊天记录（最多10条）
            auto& msgs = chatHistory[contactName];
            int startIdx = max(0, (int)msgs.size() - 10);
            for (int i = startIdx; i < msgs.size(); ++i) {
                const auto& msg = msgs[i];
                if (msg.isSelf) {
                    setColor(10);
                    cout << "  [你] ";
                }
                else {
                    setColor(14);
                    cout << "  [" << msg.sender << "] ";
                }
                resetColor();
                cout << msg.content << endl;
            }

            // 分隔线
            cout << "╠══════════════════════════════════════════╣" << endl;
            cout << "║  [B]返回  [S]发送消息  [R]刷新        ║" << endl;
            cout << "╚══════════════════════════════════════════╝" << endl;

            setColor(7);
            char cmd = _getch();

            if (cmd == 'b' || cmd == 'B') {
                inChat = false;
                continue;
            }
            else if (cmd == 'r' || cmd == 'R') {
                // 随机生成新消息（异常消息）
                if (rand() % 100 < 40) {
                    string glitchMsg;
                    int len = 5 + rand() % 15;
                    for (int i = 0; i < len; ++i) {
                        glitchMsg += randomChar();
                    }
                    msgs.push_back({ contactName, glitchMsg, false });
                    contacts[selectedContact].unreadCount++;
                    setColor(12);
                    cout << "\n[收到新消息]";
                    resetColor();
                    delay(300);
                }
                else {
                    // 普通消息
                    vector<string> normalReplies = {
                        "...",
                        "你在哪里？",
                        "快离开那里",
                        "有人在找你",
                        "你不该打开这个",
                        "一切都会好起来的",
                        "我建议你今晚别出门",
                        "找到出口了吗？",
                        "他们还在找你",
                        "时间不多了"
                    };
                    string reply = normalReplies[rand() % normalReplies.size()];
                    msgs.push_back({ contactName, reply, false });
                    contacts[selectedContact].unreadCount++;
                    setColor(11);
                    cout << "\n[" << contactName << "] " << reply;
                    resetColor();
                    delay(200);

                    // 如果联系人未知，增加恐怖感
                    if (contactName == "[未知联系人]") {
                        glitchCount++;
                        if (glitchCount > 3) {
                            setColor(12);
                            cout << "\n[警告] 你似乎不应该和这个联系人对话...";
                            resetColor();
                            delay(500);

                            // 触发系统崩溃效果
                            if (glitchCount > 5) {
                                clearScreen();
                                setColor(12);
                                for (int i = 0; i < 20; ++i) {
                                    string line;
                                    for (int j = 0; j < 40; ++j) {
                                        line += randomChar();
                                    }
                                    cout << line << endl;
                                }
                                typewriter("\n[系统异常] 微信已崩溃");
                                resetColor();
                                waitAnyKey();
                                inChat = false;
                                exitWechat = true;
                                break;
                            }
                        }
                    }
                }
                continue;
            }
            else if (cmd == 's' || cmd == 'S') {
                // 发送消息
                clearScreen();
                setColor(10);
                cout << "输入要发送的消息（按回车发送）: ";
                resetColor();
                string msgContent;
                cin.ignore();
                getline(cin, msgContent);

                if (!msgContent.empty()) {
                    // 检查是否包含特定关键词
                    bool hasTrigger = false;
                    if (msgContent.find("114514") != string::npos ||
                        msgContent.find("密码") != string::npos ||
                        msgContent.find("真相") != string::npos) {

                        setColor(12);
                        typewriter("\n[你感觉到手机剧烈震动...]");
                        resetColor();
                        delay(300);

                        // 触发特殊响应
                        if (contactName == "[未知联系人]") {
                            setColor(13);
                            typewriter("\n[未知联系人] 你终于明白了...");
                            typewriter("[未知联系人] ##@%@%#@??是唯一的出路");
                            typewriter("[未知联系人] 但记住... 它知道你在哪里");
                            resetColor();
                        }
                        else {
                            // 所有联系人都开始乱码
                            for (int i = 0; i < 5; ++i) {
                                string chaos;
                                for (int j = 0; j < 20; ++j) {
                                    chaos += randomChar();
                                }
                                setColor(12);
                                typewriter("[" + contactName + "] " + chaos, 8);
                                resetColor();
                                delay(150);
                            }
                            setColor(12);
                            typewriter("\n[所有消息都变成了乱码...]");
                            resetColor();
                            delay(300);
                        }
                        hasTrigger = true;
                        inChat = false;
                        exitWechat = true;
                        break;
                    }

                    // 正常发送消息
                    msgs.push_back({ "你", msgContent, true });

                    // AI自动回复
                    delay(300);
                    if (rand() % 100 < 70) {
                        vector<string> responses;
                        if (contactName == "[未知联系人]") {
                            responses = {
                                "我知道你在哪里",
                                "你逃不掉的",
                                "它就在你身后",
                                "你听到脚步声了吗",
                                "你打开了一扇不该开的门",
                                "这是你的选择"
                            };
                        }
                        else {
                            responses = {
                                "收到",
                                "好的，我知道了",
                                "你在哪里？现在安全吗？",
                                "我也很担心...",
                                "先保护好自己",
                                "保持联系",
                                "...",
                                "不要再回复了",
                                "马上离开那里！",
                                "我听到有声音..."
                            };
                        }
                        string reply = responses[rand() % responses.size()];
                        msgs.push_back({ contactName, reply, false });
                        contacts[selectedContact].unreadCount++;

                        if (contactName == "[未知联系人]") {
                            setColor(12);
                            cout << "\n[" << contactName << "] " << reply;
                            resetColor();
                            delay(400);

                            glitchCount++;
                            if (glitchCount > 4) {
                                setColor(12);
                                typewriter("\n[你的手机屏幕开始扭曲...]");
                                typewriter("[所有联系人都消失了]");
                                resetColor();
                                waitAnyKey();
                                inChat = false;
                                exitWechat = true;
                                break;
                            }
                        }
                        else {
                            setColor(11);
                            cout << "\n[" << contactName << "] " << reply;
                            resetColor();
                            delay(200);
                        }
                    }
                }
                continue;
            }
        }

        // 如果退出微信循环或者崩溃，跳出外层
        if (exitWechat) {
            break;
        }
    }

    // 微信场景结束
    if (exitWechat) {
        clearScreen();
        setColor(12);
        typewriter("========================================", 20);
        typewriter("       微信连接断开", 25);
        typewriter("========================================", 20);
        setColor(7);
        typewriter("\n你关掉了手机，感到一阵寒意。");
        typewriter("手机屏幕上最后的画面，是你自己的倒影...");
        typewriter("但那个倒影在对你笑。");
        typewriter("\n你意识到——你不能再留在这里了。");
        waitAnyKey();
    }
}
// ============ 修复后的医院追逐战（多区域类型） ============
// ============ 结构体和枚举定义 ============

// 区域类型枚举
enum AreaType {
    AREA_CORRIDOR,      // 走廊
    AREA_LOBBY,         // 大厅
    AREA_MAZE,          // 迷宫
    AREA_WARD,          // 病房
    AREA_STORAGE,       // 仓库
    AREA_SPIRAL,        // 螺旋楼梯
    AREA_PHARMACY,      // 药房
    AREA_SURGERY        // 手术区
};

// 区域类型信息
struct AreaTypeInfo {
    string name;
    int minWidth, maxWidth;
    int minHeight, maxHeight;
    int obstacleDensity;
    int roomDensity;
    int corridorDensity;
    bool canSpawnEntity;
    int maxEntities;
    char symbol;
    string description;
};

// 实体（怪物）
struct Entity {
    int x, y;
    bool isActive;
    int moveCounter;
    char symbol;
    int speed;
    int hp;
};

// 士兵
struct Soldier {
    int x, y;
    bool isActive;
    int moveCounter;
    char symbol;
    int shootCooldown;
};

// 子弹
struct Bullet {
    int x, y;
    int count;
    bool exists;
};

// 玩家
struct Player {
    int x, y;
    int ammo = 0;
    int maxAmmo = 30;
    bool hasGun = true;
    int shootCooldown = 0;
};

// 区域配置
map<AreaType, AreaTypeInfo> areaConfigs = {
    {AREA_CORRIDOR, {"走廊", 55, 80, 8, 14, 3, 1, 3, true, 6, 'C',
        "狭长的走廊，两侧是病房"}},
    {AREA_LOBBY, {"大厅", 35, 55, 20, 30, 3, 2, 1, true, 5, 'L',
        "宽敞的大厅，有柱子支撑"}},
    {AREA_MAZE, {"迷宫", 25, 35, 15, 22, 7, 3, 6, true, 3, 'M',
        "复杂的迷宫，怪物稀少但容易迷路"}},
    {AREA_WARD, {"病房", 40, 55, 18, 28, 3, 8, 2, true, 7, 'W',
        "多个病房区域，每个房间都有病床"}},
    {AREA_STORAGE, {"仓库", 30, 45, 15, 22, 8, 2, 2, false, 0, 'S',
        "堆满杂物的仓库，怪物不会出现"}},
    {AREA_SPIRAL, {"螺旋楼梯", 28, 32, 28, 32, 4, 1, 5, true, 2, 'P',
        "独特的螺旋结构，怪物稀少"}},
    {AREA_PHARMACY, {"药房", 25, 40, 15, 22, 2, 5, 3, false, 0, 'R',
        "整齐的药房，怪物不会出现"}},
    {AREA_SURGERY, {"手术区", 45, 60, 20, 28, 4, 4, 2, true, 6, 'O',
        "手术室区域，有多个手术台"}}
};
// 安全访问场景地图
bool isValidCell(const vector<vector<char>>& scene, int x, int y) {
    if (scene.empty() || scene[0].empty()) return false;
    int height = scene.size();
    int width = scene[0].size();
    return x >= 0 && x < width && y >= 0 && y < height;
}

// 安全获取场景单元格
char getCell(const vector<vector<char>>& scene, int x, int y) {
    if (!isValidCell(scene, x, y)) return '#';
    return scene[y][x];
}

// 安全设置场景单元格
void setCell(vector<vector<char>>& scene, int x, int y, char val) {
    if (!isValidCell(scene, x, y)) return;
    scene[y][x] = val;
}

// 生成区域地图（修复越界问题）
vector<vector<char>> generateAreaMapSafe(AreaType type, int& width, int& height,
    int& px, int& py, int& exitX, int& exitY,
    vector<Bullet>& bullets) {
    AreaTypeInfo config = areaConfigs[type];
    width = config.minWidth + rand() % (config.maxWidth - config.minWidth + 1);
    height = config.minHeight + rand() % (config.maxHeight - config.minHeight + 1);

    // 确保尺寸至少为10
    width = max(10, width);
    height = max(10, height);

    vector<vector<char>> scene(height, vector<char>(width, ' '));

    // 边界
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
                scene[i][j] = '#';
            }
        }
    }

    // 根据类型生成结构（安全版本）
    switch (type) {
    case AREA_CORRIDOR: {
        if (height > 4 && width > 8) {
            int mainY = height / 2;
            for (int j = 4; j < width - 4; ++j) {
                if (j >= 0 && j < width && mainY >= 0 && mainY < height) {
                    scene[mainY][j] = ' ';
                }
            }
            for (int i = 0; i < 3 && i < width / 4; ++i) {
                int bx = 8 + i * (width / 4);
                if (bx >= 0 && bx < width) {
                    for (int y = 2; y < height - 2; ++y) {
                        if (abs(y - mainY) > 2) {
                            if (y == 2 || y == height - 3) {
                                if (y >= 0 && y < height && bx >= 0 && bx < width)
                                    scene[y][bx] = '#';
                            }
                            else {
                                if (y >= 0 && y < height && bx >= 0 && bx < width)
                                    scene[y][bx] = ' ';
                            }
                        }
                    }
                }
            }
        }
        break;
    }
    case AREA_LOBBY: {
        if (width > 10 && height > 10) {
            int centerX = width / 2;
            int centerY = height / 2;
            vector<pair<int, int>> pillars = {
                {centerX - 8, centerY - 6},
                {centerX + 8, centerY - 6},
                {centerX - 8, centerY + 6},
                {centerX + 8, centerY + 6}
            };
            for (auto& p : pillars) {
                for (int dy = -1; dy <= 1; ++dy) {
                    for (int dx = -1; dx <= 1; ++dx) {
                        int nx = p.first + dx;
                        int ny = p.second + dy;
                        if (nx > 0 && nx < width - 1 && ny > 0 && ny < height - 1) {
                            scene[ny][nx] = '#';
                        }
                    }
                }
            }
            if (centerX - 5 >= 0 && centerX + 5 < width && centerY + 10 < height) {
                for (int x = centerX - 5; x <= centerX + 5; ++x) {
                    scene[centerY + 10][x] = '#';
                    if (x == centerX && centerY + 9 < height) {
                        scene[centerY + 9][x] = ' ';
                    }
                }
            }
        }
        break;
    }
    case AREA_MAZE: {
        // 迷宫 - 小尺寸
        vector<pair<int, int>> walls = {
            {6,4},{7,4},{8,4},{9,4},{10,4},
            {12,4},{13,4},{14,4},{15,4},{16,4},
            {4,6},{4,7},{4,8},{4,9},{4,10},
            {18,6},{18,7},{18,8},{18,9},{18,10},
            {6,12},{7,12},{8,12},{9,12},{10,12},
            {12,12},{13,12},{14,12},{15,12},{16,12},
            {8,6},{8,7},{8,8},{8,9},{8,10},
            {14,6},{14,7},{14,8},{14,9},{14,10}
        };
        for (auto& w : walls) {
            if (w.first < width - 1 && w.second < height - 1) {
                scene[w.second][w.first] = '#';
            }
        }
        break;
    }
    case AREA_WARD: {
        if (width > 8 && height > 8) {
            int roomsPerRow = min(3 + rand() % 3, (width - 6) / 4);
            roomsPerRow = max(1, roomsPerRow);
            int roomCount = min(roomsPerRow * 2, 8);
            for (int i = 0; i < roomCount; ++i) {
                int row = i / roomsPerRow;
                int col = i % roomsPerRow;
                int rx = 3 + col * ((width - 6) / roomsPerRow);
                int ry = 3 + row * ((height - 6) / 2);
                int rw = (width - 6) / roomsPerRow - 2;
                int rh = (height - 6) / 2 - 2;
                if (rw < 3) rw = 3;
                if (rh < 3) rh = 3;
                for (int y = ry; y < min(ry + rh, height - 2); ++y) {
                    for (int x = rx; x < min(rx + rw, width - 2); ++x) {
                        if (y == ry || y == ry + rh - 1 || x == rx || x == rx + rw - 1) {
                            scene[y][x] = '#';
                        }
                        else {
                            scene[y][x] = ' ';
                        }
                    }
                }
                if (ry + rh / 2 < height && rx + rw / 2 < width) {
                    scene[ry][rx + rw / 2] = ' ';
                    if (ry + 1 < height && rx + 2 < width) {
                        scene[ry + 1][rx + 2] = 'B';
                    }
                    if (ry + 1 < height && rx + rw - 3 < width && rx + rw - 3 >= 0) {
                        scene[ry + 1][rx + rw - 3] = 'B';
                    }
                }
            }
        }
        break;
    }
    case AREA_STORAGE: {
        for (int i = 4; i < height - 4; i += 4) {
            for (int j = 4; j < width - 4; j += 5) {
                if (i >= 0 && i < height && j >= 0 && j < width && scene[i][j] != '#') {
                    scene[i][j] = '#';
                    if (j + 1 < width) scene[i][j + 1] = '#';
                }
            }
        }
        for (int i = 0; i < min(8, (width * height) / 20); ++i) {
            int cx = 3 + rand() % max(1, width - 8);
            int cy = 3 + rand() % max(1, height - 8);
            for (int y = cy; y < min(cy + 3, height - 2); ++y) {
                for (int x = cx; x < min(cx + 4, width - 2); ++x) {
                    if (x >= 0 && x < width && y >= 0 && y < height) {
                        if (y == cy || y == cy + 2 || x == cx || x == cx + 3) {
                            scene[y][x] = '#';
                        }
                        else {
                            scene[y][x] = ' ';
                        }
                    }
                }
            }
        }
        break;
    }
    case AREA_SPIRAL: {
        if (width > 6 && height > 6) {
            int cx = width / 2;
            int cy = height / 2;
            int radius = min(width, height) / 2 - 3;
            radius = max(3, radius);

            for (int angle = 0; angle < 360; angle += 5) {
                double rad = angle * 3.14159 / 180;
                int x = cx + (int)(radius * cos(rad));
                int y = cy + (int)(radius * sin(rad));
                if (x > 0 && x < width - 1 && y > 0 && y < height - 1) {
                    if (angle % 20 == 0) {
                        scene[y][x] = ' ';
                    }
                    else {
                        scene[y][x] = '#';
                    }
                }
            }
            int innerRadius = radius / 2;
            if (innerRadius >= 2) {
                for (int angle = 0; angle < 360; angle += 10) {
                    double rad = angle * 3.14159 / 180;
                    int x = cx + (int)(innerRadius * cos(rad));
                    int y = cy + (int)(innerRadius * sin(rad));
                    if (x > 0 && x < width - 1 && y > 0 && y < height - 1) {
                        scene[y][x] = '#';
                    }
                }
            }
            if (cx >= 0 && cx < width && cy >= 0 && cy < height) {
                scene[cy][cx] = ' ';
                if (cy - 1 >= 0) scene[cy - 1][cx] = ' ';
                if (cy + 1 < height) scene[cy + 1][cx] = ' ';
                if (cx - 1 >= 0) scene[cy][cx - 1] = ' ';
                if (cx + 1 < width) scene[cy][cx + 1] = ' ';
            }
        }
        break;
    }
    case AREA_PHARMACY: {
        for (int i = 3; i < height - 3; i += 3) {
            for (int j = 3; j < width - 3; j += 3) {
                if (i >= 0 && i < height && j >= 0 && j < width && scene[i][j] != '#') {
                    scene[i][j] = '#';
                }
            }
        }
        if (height > 4 && width > 8) {
            int counterY = height / 2;
            for (int x = 4; x < width - 4; ++x) {
                if (x >= 0 && x < width && counterY >= 0 && counterY < height) {
                    scene[counterY][x] = '#';
                    if (x % 5 == 0 && counterY - 1 >= 0) {
                        scene[counterY - 1][x] = ' ';
                    }
                }
            }
        }
        break;
    }
    case AREA_SURGERY: {
        if (width > 10 && height > 10) {
            for (int i = 0; i < 4; ++i) {
                int row = i / 2;
                int col = i % 2;
                int rx = 4 + col * ((width - 8) / 2);
                int ry = 4 + row * ((height - 8) / 2);
                int rw = (width - 8) / 2 - 2;
                int rh = (height - 8) / 2 - 2;
                if (rw < 4) rw = 4;
                if (rh < 4) rh = 4;
                for (int y = ry; y < min(ry + rh, height - 2); ++y) {
                    for (int x = rx; x < min(rx + rw, width - 2); ++x) {
                        if (y == ry || y == ry + rh - 1 || x == rx || x == rx + rw - 1) {
                            scene[y][x] = '#';
                        }
                    }
                }
                if (ry + rh / 2 < height && rx + rw / 2 < width) {
                    int cx2 = rx + rw / 2;
                    int cy2 = ry + rh / 2;
                    if (cy2 >= 0 && cy2 < height && cx2 >= 0 && cx2 < width) {
                        scene[cy2][cx2] = 'O';
                        if (cy2 - 1 >= 0) scene[cy2 - 1][cx2] = 'O';
                        if (cy2 + 1 < height) scene[cy2 + 1][cx2] = 'O';
                    }
                }
            }
        }
        break;
    }
    }

    // 放置玩家（确保在有效位置）
    px = 2 + rand() % min(6, width - 4);
    py = height - 3 - rand() % min(4, height - 4);
    px = max(1, min(px, width - 2));
    py = max(1, min(py, height - 2));
    if (px >= 0 && px < width && py >= 0 && py < height) {
        scene[py][px] = ' ';
    }

    // 放置出口
    exitX = width - 3 - rand() % min(6, width - 4);
    exitY = 2 + rand() % min(3, height - 4);
    exitX = max(1, min(exitX, width - 2));
    exitY = max(1, min(exitY, height - 2));
    if (exitX >= 0 && exitX < width && exitY >= 0 && exitY < height) {
        scene[exitY][exitX] = 'X';
    }

    // 确保玩家和出口不重叠
    if (px == exitX && py == exitY) {
        exitX = max(1, exitX + 1);
        if (exitX < width && exitY < height) {
            scene[exitY][exitX] = 'X';
        }
    }

    // 清理路径
    int startY = max(0, min(py, exitY) - 2);
    int endY = min(height - 1, max(py, exitY) + 2);
    int startX = max(0, min(px, exitX) - 2);
    int endX = min(width - 1, max(px, exitX) + 2);
    for (int i = startY; i <= endY; ++i) {
        for (int j = startX; j <= endX; ++j) {
            if (i >= 0 && i < height && j >= 0 && j < width && scene[i][j] == '#') {
                if (rand() % 100 < 35) scene[i][j] = ' ';
            }
        }
    }

    // 生成弹药
    bullets.clear();
    int bulletCount = 1 + rand() % min(5, (width * height) / 20);
    for (int i = 0; i < bulletCount; ++i) {
        int bx = 3 + rand() % max(1, width - 6);
        int by = 3 + rand() % max(1, height - 6);
        if (bx >= 0 && bx < width && by >= 0 && by < height) {
            if (scene[by][bx] != '#' && scene[by][bx] != 'X' && !(bx == px && by == py)) {
                int count = 1 + rand() % 4;
                bullets.push_back({ bx, by, count, true });
            }
        }
    }

    return scene;
}

// 射击函数（修复）
bool shootEntities(vector<Entity>& entities, Player& player, int px, int py, int range = 15) {
    if (player.ammo <= 0 || player.shootCooldown > 0) {
        return false;
    }

    // 收集射程内的实体
    vector<Entity*> targets;
    for (auto& entity : entities) {
        if (!entity.isActive) continue;
        int dist = abs(entity.x - px) + abs(entity.y - py);
        if (dist <= range) {
            targets.push_back(&entity);
        }
    }

    if (targets.empty()) {
        setColor(14);
        cout << "\n[手枪] 射程内没有目标！";
        resetColor();
        return false;
    }

    // 找到最小距离
    int minDist = 999;
    for (auto* target : targets) {
        int dist = abs(target->x - px) + abs(target->y - py);
        minDist = min(minDist, dist);
    }

    // 对最小距离的所有实体造成伤害
    int hitCount = 0;
    for (auto* target : targets) {
        int dist = abs(target->x - px) + abs(target->y - py);
        if (dist == minDist) {
            target->hp--;
            hitCount++;
            if (target->hp <= 0) {
                target->isActive = false;
            }
        }
    }

    player.ammo--;
    player.shootCooldown = 3;

    if (hitCount > 0) {
        setColor(10);
        cout << "\n[手枪] 开火！击中 " << hitCount << " 个实体！";
        resetColor();
        if (minDist == 1) {
            setColor(12);
            cout << "\n[手枪] 零距离射击！实体被击晕！";
            resetColor();
        }
        return true;
    }
    return false;
}

// 主游戏函数（修复）
void hospitalChaseWithAreas() {
    clearScreen();
    setColor(12);
    typewriter("=== 医院追逐战 ===", 25);
    setColor(7);
    typewriter("\n你进入了医院，这里充满了各种区域...");
    typewriter("你需要穿越不同区域找到真正的大门！");
    typewriter("按 [空格键] 射击最近的实体！");
    typewriter("每种区域都有独特的结构和危险程度！\n");
    waitAnyKey();

    // 初始走廊
    const int INITIAL_WIDTH = 50;
    const int INITIAL_HEIGHT = 12;
    vector<vector<char>> scene(INITIAL_HEIGHT, vector<char>(INITIAL_WIDTH, ' '));

    for (int i = 0; i < INITIAL_HEIGHT; ++i) {
        for (int j = 0; j < INITIAL_WIDTH; ++j) {
            if (i == 0 || i == INITIAL_HEIGHT - 1 || j == 0 || j == INITIAL_WIDTH - 1) {
                scene[i][j] = '#';
            }
            else if (i == 3 || i == 6) {
                if (j > 10 && j < 20) scene[i][j] = '#';
                if (j > 30 && j < 40) scene[i][j] = '#';
            }
            else {
                scene[i][j] = ' ';
            }
        }
    }

    Player player;
    player.x = 2;
    player.y = 6;
    player.ammo = 5;
    player.shootCooldown = 0;

    int exitX = 45, exitY = 6;
    if (exitX < INITIAL_WIDTH && exitY < INITIAL_HEIGHT) {
        scene[exitY][exitX] = 'X';
    }

    bool escaped = false;
    bool gameOver = false;
    int sceneCount = 0;

    // 生成区域序列
    vector<AreaType> areaSequence;
    for (int t = 0; t < 8; ++t) {
        areaSequence.push_back((AreaType)t);
    }
    for (int i = 0; i < 12 + rand() % 8; ++i) {
        areaSequence.push_back((AreaType)(rand() % 8));
    }
    shuffle(areaSequence.begin(), areaSequence.end(), gen);
    int totalScenes = areaSequence.size();
    if (totalScenes < 10) totalScenes = 10;

    vector<Entity> entities;
    vector<Soldier> soldiers;
    vector<Bullet> bullets;
    int entitySpawnTimer = 0;
    int soldierSpawnTimer = 0;
    const int MAX_SOLDIERS = 2;

    // 初始实体（在走廊中）
    for (int i = 0; i < 3; ++i) {
        int ex = 8 + rand() % 20;
        int ey = 2 + rand() % 8;
        if (ex < INITIAL_WIDTH && ey < INITIAL_HEIGHT) {
            entities.push_back({ ex, ey, true, 0, 'M', 1 + rand() % 3, 3 });
        }
    }

    bullets.push_back({ 10, 6, 3, true });
    bullets.push_back({ 25, 3, 2, true });

    int currentWidth = INITIAL_WIDTH;
    int currentHeight = INITIAL_HEIGHT;
    AreaType currentArea = AREA_CORRIDOR;
    int minDistance = 999;

    while (!escaped && !gameOver) {
        clearScreen();
        setColor(12);
        AreaTypeInfo areaInfo = areaConfigs[currentArea];
        cout << "╔══════════════════════════════════════════════════════════╗\n";
        cout << "║  " << areaInfo.name << " - 场景 " << setw(2) << sceneCount + 1 << "/" << totalScenes << "  ";
        cout << string(max(0, 38 - (int)areaInfo.name.length()), ' ') << "║\n";
        cout << "╠══════════════════════════════════════════════════════════╣\n";
        cout << "║  " << areaInfo.description;
        cout << string(max(0, 40 - (int)areaInfo.description.length()), ' ') << "║\n";
        if (!areaInfo.canSpawnEntity) {
            setColor(10);
            cout << "║  [安全区域 - 不会出现怪物]";
            cout << string(22, ' ') << "║\n";
            resetColor();
        }
        else {
            cout << "║  怪物上限: " << areaInfo.maxEntities;
            cout << string(30, ' ') << "║\n";
        }
        cout << "╚══════════════════════════════════════════════════════════╝\n";
        setColor(7);

        // 渲染地图（安全检查）
        if (!scene.empty() && !scene[0].empty()) {
            cout << "   ";
            for (int j = 0; j < currentWidth && j < 60; j += 2) {
                cout << (j / 2) % 10;
            }
            cout << endl;

            for (int i = 0; i < currentHeight; ++i) {
                cout << setw(2) << i % 10 << " ";
                for (int j = 0; j < currentWidth; ++j) {
                    bool isEntity = false;
                    bool isSoldier = false;
                    bool isBullet = false;

                    // 检查实体
                    for (const auto& entity : entities) {
                        if (entity.isActive && entity.x == j && entity.y == i) {
                            isEntity = true;
                            if (entity.hp > 1) {
                                setColor(12);
                            }
                            else {
                                setColor(13);
                            }
                            cout << 'M';
                            resetColor();
                            break;
                        }
                    }

                    // 检查弹药
                    if (!isEntity) {
                        for (const auto& bullet : bullets) {
                            if (bullet.exists && bullet.x == j && bullet.y == i) {
                                isBullet = true;
                                setColor(14);
                                cout << 'B';
                                resetColor();
                                break;
                            }
                        }
                    }

                    // 检查士兵
                    if (!isEntity && !isBullet) {
                        for (const auto& soldier : soldiers) {
                            if (soldier.isActive && soldier.x == j && soldier.y == i) {
                                isSoldier = true;
                                setColor(10);
                                cout << 'S';
                                resetColor();
                                break;
                            }
                        }
                    }

                    if (!isEntity && !isBullet && !isSoldier) {
                        if (i == player.y && j == player.x) {
                            setColor(10);
                            cout << 'H';
                            resetColor();
                        }
                        else {
                            if (i >= 0 && i < currentHeight && j >= 0 && j < currentWidth) {
                                char cell = scene[i][j];
                                if (cell == '#') {
                                    setColor(8);
                                    cout << '#';
                                    resetColor();
                                }
                                else if (cell == 'X') {
                                    setColor(10);
                                    cout << 'X';
                                    resetColor();
                                }
                                else if (cell == 'B') {
                                    setColor(11);
                                    cout << 'B';
                                    resetColor();
                                }
                                else if (cell == 'O') {
                                    setColor(11);
                                    cout << 'O';
                                    resetColor();
                                }
                                else {
                                    cout << cell;
                                }
                            }
                            else {
                                cout << ' ';
                            }
                        }
                    }
                }
                cout << endl;
            }
        }

        // 状态栏
        cout << "\n 位置: (" << player.x << "," << player.y << ")";
        cout << " 弹药: " << player.ammo << "/" << player.maxAmmo;
        cout << " 怪物: " << entities.size() << "/" << areaInfo.maxEntities;
        cout << " 剩余: " << totalScenes - sceneCount << " 个场景";
        cout << "\n";

        // 距离警告
        minDistance = 999;
        bool caught = false;
        for (auto& entity : entities) {
            if (!entity.isActive) continue;
            int dist = abs(entity.x - player.x) + abs(entity.y - player.y);
            minDistance = min(minDistance, dist);
            if (dist == 0) {
                caught = true;
                break;
            }
        }

        if (caught) {
            setColor(12);
            cout << "\n[!!!] 怪物抓住了你！";
            resetColor();
            delay(200);

            bool shot = shootEntities(entities, player, player.x, player.y, 1);
            if (shot) {
                setColor(10);
                cout << "\n[手枪] 零距离射击！怪物被击杀！";
                resetColor();
                delay(300);
                continue;
            }
            else if (player.ammo <= 0) {
                setColor(12);
                cout << "\n[游戏结束] 没有弹药自卫！";
                resetColor();
                gameOver = true;
                break;
            }
        }

        if (minDistance < 3) {
            setColor(12);
            cout << " █████ 怪物就在附近！ █████ ";
        }
        else if (minDistance < 7) {
            setColor(14);
            cout << " >>> 听到脚步声接近 <<< ";
        }
        else {
            setColor(7);
            cout << " ● 暂时安全 ● ";
        }

        cout << "\n\n[WASD] 移动 [空格] 射击 [E] 拾取 [Q] 状态\n";

        // 输入处理
        char c = _getch();
        int nx = player.x, ny = player.y;

        if (c == 'w' || c == 'W') ny--;
        else if (c == 's' || c == 'S') ny++;
        else if (c == 'a' || c == 'A') nx--;
        else if (c == 'd' || c == 'D') nx++;
        else if (c == ' ') {
            shootEntities(entities, player, player.x, player.y);
            delay(200);
            continue;
        }
        else if (c == 'e' || c == 'E') {
            bool picked = false;
            for (auto& bullet : bullets) {
                if (bullet.exists && bullet.x == player.x && bullet.y == player.y) {
                    int amount = min(bullet.count, player.maxAmmo - player.ammo);
                    if (amount > 0) {
                        player.ammo += amount;
                        bullet.count -= amount;
                        if (bullet.count <= 0) {
                            bullet.exists = false;
                        }
                        setColor(10);
                        cout << "\n[拾取] 捡到 " << amount << " 发子弹！";
                        resetColor();
                        picked = true;
                        delay(300);
                        break;
                    }
                    else {
                        setColor(14);
                        cout << "\n[拾取] 弹药已满！";
                        resetColor();
                        delay(200);
                        picked = true;
                        break;
                    }
                }
            }
            if (!picked) {
                setColor(8);
                cout << "\n[拾取] 这里没有子弹。";
                resetColor();
                delay(200);
            }
            continue;
        }
        else if (c == 'q' || c == 'Q') {
            cout << "\n╔══════════ 状态信息 ══════════╗\n";
            cout << "║ 区域: " << areaInfo.name << string(20 - areaInfo.name.length(), ' ') << "║\n";
            cout << "║ 场景: " << sceneCount + 1 << "/" << totalScenes << string(15, ' ') << "║\n";
            cout << "║ 弹药: " << player.ammo << "/" << player.maxAmmo << string(16, ' ') << "║\n";
            cout << "║ 怪物: " << entities.size() << "/" << areaInfo.maxEntities << string(16, ' ') << "║\n";
            cout << "║ 距离: " << minDistance << " 格" << string(17, ' ') << "║\n";
            cout << "╚═══════════════════════════════╝\n";
            waitAnyKey();
            continue;
        }

        // 碰撞检测
        if (nx > 0 && nx < currentWidth - 1 && ny > 0 && ny < currentHeight - 1) {
            if (ny >= 0 && ny < currentHeight && nx >= 0 && nx < currentWidth) {
                if (scene[ny][nx] != '#') {
                    player.x = nx;
                    player.y = ny;
                }
            }
        }

        if (player.shootCooldown > 0) player.shootCooldown--;

        // 实体AI（安全检查）
        if (areaConfigs[currentArea].canSpawnEntity) {
            for (auto& entity : entities) {
                if (!entity.isActive) continue;

                entity.moveCounter++;
                int moveInterval = max(1, 4 - entity.speed);

                if (entity.moveCounter % moveInterval == 0) {
                    int dx = player.x - entity.x;
                    int dy = player.y - entity.y;
                    int distance = abs(dx) + abs(dy);

                    if (entity.hp < 2) entity.speed = max(1, entity.speed - 1);

                    if (distance < 20) {
                        vector<pair<int, int>> bestDirs;
                        if (abs(dx) > abs(dy)) {
                            bestDirs = { {dx > 0 ? 1 : -1, 0}, {0, dy > 0 ? 1 : -1} };
                        }
                        else {
                            bestDirs = { {0, dy > 0 ? 1 : -1}, {dx > 0 ? 1 : -1, 0} };
                        }

                        bestDirs.push_back({ dx > 0 ? 1 : -1, dy > 0 ? 1 : -1 });
                        bestDirs.push_back({ -dx > 0 ? 1 : -1, -dy > 0 ? 1 : -1 });

                        bool moved = false;
                        for (const auto& dir : bestDirs) {
                            int newX = entity.x + dir.first;
                            int newY = entity.y + dir.second;

                            if (newX > 0 && newX < currentWidth - 1 &&
                                newY > 0 && newY < currentHeight - 1) {
                                if (newY >= 0 && newY < currentHeight && newX >= 0 && newX < currentWidth) {
                                    if (scene[newY][newX] != '#') {
                                        bool overlap = false;
                                        for (const auto& other : entities) {
                                            if (&other != &entity && other.isActive &&
                                                other.x == newX && other.y == newY) {
                                                overlap = true;
                                                break;
                                            }
                                        }

                                        if (!overlap) {
                                            entity.x = newX;
                                            entity.y = newY;
                                            moved = true;
                                            break;
                                        }
                                    }
                                }
                            }
                        }

                        if (!moved) {
                            vector<pair<int, int>> randomDirs = { {1,0}, {-1,0}, {0,1}, {0,-1} };
                            shuffle(randomDirs.begin(), randomDirs.end(), gen);
                            for (const auto& dir : randomDirs) {
                                int newX = entity.x + dir.first;
                                int newY = entity.y + dir.second;
                                if (newX > 0 && newX < currentWidth - 1 &&
                                    newY > 0 && newY < currentHeight - 1) {
                                    if (newY >= 0 && newY < currentHeight && newX >= 0 && newX < currentWidth) {
                                        if (scene[newY][newX] != '#') {
                                            entity.x = newX;
                                            entity.y = newY;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    else {
                        vector<pair<int, int>> dirs = { {1,0}, {-1,0}, {0,1}, {0,-1} };
                        shuffle(dirs.begin(), dirs.end(), gen);
                        for (const auto& dir : dirs) {
                            int newX = entity.x + dir.first;
                            int newY = entity.y + dir.second;
                            if (newX > 0 && newX < currentWidth - 1 &&
                                newY > 0 && newY < currentHeight - 1) {
                                if (newY >= 0 && newY < currentHeight && newX >= 0 && newX < currentWidth) {
                                    if (scene[newY][newX] != '#') {
                                        entity.x = newX;
                                        entity.y = newY;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }

                if (entity.x == player.x && entity.y == player.y) {
                    gameOver = true;
                    break;
                }
            }
        }

        // 士兵AI（安全检查）
        for (auto& soldier : soldiers) {
            if (!soldier.isActive) continue;

            soldier.moveCounter++;
            if (soldier.moveCounter % 4 == 0) {
                Entity* target = nullptr;
                int minDist = 999;

                for (auto& entity : entities) {
                    if (!entity.isActive) continue;
                    int dist = abs(entity.x - soldier.x) + abs(entity.y - soldier.y);
                    if (dist < minDist) {
                        minDist = dist;
                        target = &entity;
                    }
                }

                if (target && minDist < 15) {
                    int dx = target->x - soldier.x;
                    int dy = target->y - soldier.y;

                    vector<pair<int, int>> dirs;
                    if (abs(dx) > abs(dy)) {
                        dirs = { {dx > 0 ? 1 : -1, 0}, {0, dy > 0 ? 1 : -1} };
                    }
                    else {
                        dirs = { {0, dy > 0 ? 1 : -1}, {dx > 0 ? 1 : -1, 0} };
                    }

                    for (const auto& dir : dirs) {
                        int newX = soldier.x + dir.first;
                        int newY = soldier.y + dir.second;
                        if (newX > 0 && newX < currentWidth - 1 &&
                            newY > 0 && newY < currentHeight - 1) {
                            if (newY >= 0 && newY < currentHeight && newX >= 0 && newX < currentWidth) {
                                if (scene[newY][newX] != '#') {
                                    soldier.x = newX;
                                    soldier.y = newY;
                                    break;
                                }
                            }
                        }
                    }

                    if (minDist < 10 && soldier.shootCooldown <= 0) {
                        target->hp--;
                        if (target->hp <= 0) {
                            target->isActive = false;
                            setColor(10);
                            cout << "\n[士兵] 消灭了一个实体！";
                            resetColor();
                            delay(200);
                        }
                        else {
                            setColor(11);
                            cout << "\n[士兵] 击中实体！";
                            resetColor();
                            delay(100);
                        }
                        soldier.shootCooldown = 10;
                    }
                }
                else {
                    vector<pair<int, int>> dirs = { {1,0}, {-1,0}, {0,1}, {0,-1} };
                    shuffle(dirs.begin(), dirs.end(), gen);
                    for (const auto& dir : dirs) {
                        int newX = soldier.x + dir.first;
                        int newY = soldier.y + dir.second;
                        if (newX > 0 && newX < currentWidth - 1 &&
                            newY > 0 && newY < currentHeight - 1) {
                            if (newY >= 0 && newY < currentHeight && newX >= 0 && newX < currentWidth) {
                                if (scene[newY][newX] != '#') {
                                    soldier.x = newX;
                                    soldier.y = newY;
                                    break;
                                }
                            }
                        }
                    }
                }

                if (soldier.shootCooldown > 0) soldier.shootCooldown--;
            }
        }

        // 实体刷新
        if (areaConfigs[currentArea].canSpawnEntity) {
            entitySpawnTimer++;
            int maxEnt = areaConfigs[currentArea].maxEntities;
            if (entitySpawnTimer % 18 == 0 && (int)entities.size() < maxEnt) {
                vector<pair<int, int>> spawnPoints;
                for (int i = 1; i < currentHeight - 1; ++i) {
                    for (int j = 1; j < currentWidth - 1; ++j) {
                        if (i >= 0 && i < currentHeight && j >= 0 && j < currentWidth) {
                            if (scene[i][j] != '#' && scene[i][j] != 'X' &&
                                abs(j - player.x) > 10 && abs(i - player.y) > 10) {
                                bool occupied = false;
                                for (const auto& entity : entities) {
                                    if (entity.isActive && entity.x == j && entity.y == i) {
                                        occupied = true;
                                        break;
                                    }
                                }
                                if (!occupied) {
                                    spawnPoints.push_back({ j, i });
                                }
                            }
                        }
                    }
                }

                if (!spawnPoints.empty() && (int)entities.size() < maxEnt) {
                    int idx = rand() % spawnPoints.size();
                    int speed = 1 + rand() % 3;
                    int hp = 2 + rand() % 3;
                    entities.push_back({ spawnPoints[idx].first, spawnPoints[idx].second,
                                       true, 0, 'M', speed, hp });
                    setColor(12);
                    cout << "\n[新生] 新的实体出现了！";
                    resetColor();
                    delay(100);
                }
            }
        }

        // 士兵刷新
        soldierSpawnTimer++;
        if (soldierSpawnTimer % 40 == 0 && soldiers.size() < MAX_SOLDIERS && rand() % 100 < 20) {
            vector<pair<int, int>> spawnPoints;
            for (int i = 1; i < currentHeight - 1; ++i) {
                for (int j = 1; j < currentWidth - 1; ++j) {
                    if (i >= 0 && i < currentHeight && j >= 0 && j < currentWidth) {
                        if (scene[i][j] != '#' && scene[i][j] != 'X' &&
                            abs(j - player.x) > 15 && abs(i - player.y) > 15) {
                            spawnPoints.push_back({ j, i });
                        }
                    }
                }
            }

            if (!spawnPoints.empty()) {
                int idx = rand() % spawnPoints.size();
                soldiers.push_back({ spawnPoints[idx].first, spawnPoints[idx].second,
                                   true, 0, 'S', 0 });
                setColor(10);
                cout << "\n[士兵] 猎手到达了！";
                resetColor();
                delay(200);
            }
        }

        // 检查出口
        if (player.x == exitX && player.y == exitY) {
            sceneCount++;

            if (sceneCount >= totalScenes) {
                escaped = true;
                setColor(10);
                typewriter("\n╔══════════════════════════════════════╗", 10);
                typewriter("║        ★ 成功逃脱！ ★              ║", 10);
                typewriter("║   穿越了 " + to_string(sceneCount) + " 个区域！    ║", 10);
                typewriter("╚══════════════════════════════════════╝", 10);
                resetColor();
                gameState.hasEscaped = true;
                waitAnyKey();
                break;
            }
            else {
                if (sceneCount < totalScenes) {
                    AreaType nextArea = areaSequence[sceneCount];
                    AreaTypeInfo nextInfo = areaConfigs[nextArea];
                    setColor(14);
                    typewriter("\n╔══════════════════════════════════════╗", 10);
                    typewriter("║       ✓ " + areaInfo.name + " 已通过         ║", 10);
                    typewriter("║   下一个区域: " + nextInfo.name + string(max(0, 12 - (int)nextInfo.name.length()), ' ') + "   ║", 10);
                    typewriter("╚══════════════════════════════════════╝", 10);
                    resetColor();
                    waitAnyKey();

                    // 切换到下一个区域
                    currentArea = nextArea;
                    scene = generateAreaMapSafe(currentArea, currentWidth, currentHeight,
                        player.x, player.y, exitX, exitY, bullets);

                    // 重置实体
                    entities.clear();
                    if (areaConfigs[currentArea].canSpawnEntity) {
                        int initialEntities = min(2 + rand() % 2, areaConfigs[currentArea].maxEntities);
                        for (int i = 0; i < initialEntities; ++i) {
                            int ex = 2 + rand() % max(1, currentWidth - 4);
                            int ey = 2 + rand() % max(1, currentHeight - 4);
                            if (ex >= 0 && ex < currentWidth && ey >= 0 && ey < currentHeight) {
                                if (scene[ey][ex] != '#' && scene[ey][ex] != 'X') {
                                    int speed = 1 + rand() % 3;
                                    int hp = 2 + rand() % 3;
                                    entities.push_back({ ex, ey, true, 0, 'M', speed, hp });
                                }
                            }
                        }
                    }

                    soldiers.clear();
                    entitySpawnTimer = 0;
                    soldierSpawnTimer = 0;
                }
            }
        }

        if (gameOver) {
            setColor(12);
            typewriter("\n╔══════════════════════════════════════╗", 10);
            typewriter("║        ✘ 游戏结束 ✘                ║", 10);
            typewriter("║     实体抓住了你...                  ║", 10);
            typewriter("╚══════════════════════════════════════╝", 10);
            resetColor();
            waitAnyKey();
            return;
        }

        if (rand() % 100 < 2) {
            setColor(12);
            cout << "\n[尖叫] 远处传来尖叫声...";
            resetColor();
            delay(200);
        }

        // 清理死亡实体
        entities.erase(remove_if(entities.begin(), entities.end(),
            [](const Entity& e) { return !e.isActive; }), entities.end());
    }

    // 结局
    if (escaped) {
        // 最终结局...
        clearScreen();
        setColor(12);
        typewriter("========================================", 20);
        typewriter("         它 来 了", 30);
        typewriter("========================================", 20);
        typewriter("\n你看到了真相，但你也成为了真相的一部分。");
        typewriter("这座城市正在被入侵，没有人能逃脱。");
        typewriter("\n" + string(30, '='));
        typewriter("\n记住：7319 是最后的密码。");
        typewriter("\n但一切都已经太迟了...");
        typewriter("\n\n[系统强制关闭]");
        typewriter("\n游戏结束。");
        resetColor();

        MessageBox(NULL, L"感谢游玩\n\n真相永远存在，只是你选择不看",
            L"回音计划 - 结局", MB_ICONINFORMATION | MB_OK);
    }
}



// ============ 邮局内部场景（弹幕攻击 + 大火 + 螺旋阶梯） ============

struct MailBullet {
    int x, y;
    int vx, vy;
    bool isActive;
    char symbol;
    string type; // "book" 或 "letter"
};

struct FireParticle {
    int x, y;
    int life;
    int maxLife;
    char symbol;
};

struct StairNote {
    int x, y;
    string content;
    bool isRead;
    char symbol;
};

struct StairEnemy {
    int x, y;
    bool isActive;
    int hp;
    int moveTimer;
    char symbol;
};

void spiralStaircaseScene() {
    clearScreen();
    setColor(14);
    typewriter("╔══════════════════════════════════════════╗", 10);
    typewriter("║     你推开了暗门，走进了螺旋阶梯       ║", 10);
    typewriter("║     阶梯向下延伸，看不到尽头...        ║", 10);
    typewriter("║     墙壁上散落着许多纸条               ║", 10);
	typewriter("║     警告：对`U`使用`E`会使其消失       ║", 10);
    typewriter("╚══════════════════════════════════════════╝", 10);
    resetColor();
    waitAnyKey();

    // 地图尺寸
    const int MAP_W = 35;
    const int MAP_H = 25;

    // 当前楼层（1-10）
    int currentFloor = 1;
    const int TOTAL_FLOORS = 10;
    bool inStaircase = true;

    // 玩家位置
    int px = MAP_W / 2;
    int py = MAP_H / 2;

    // HP和状态
    int hp = 100;
    int maxHp = 100;
    int damageCooldown = 0;

    // 已读纸条计数
    int readCount = 0;
    int totalNotes = 0;

    // 生成当前楼层的地图
    vector<vector<char>> map(MAP_H, vector<char>(MAP_W, ' '));
    vector<StairNote> notes;
    vector<StairEnemy> enemies;

    // 楼层主题描述
    vector<string> floorThemes = {
        "【第1层】潮湿的墙壁，滴水声回荡",
        "【第2层】空气中弥漫着霉味",
        "【第3层】墙壁上有抓痕，很深",
        "【第4层】你听到了远处的低语",
        "【第5层】温度骤降，呼出白气",
        "【第6层】墙壁是红色的... 像是干涸的血",
        "【第7层】这里很安静，太安静了",
        "【第8层】你感觉有什么东西在注视你",
        "【第9层】阶梯在摇晃，像是不稳定",
        "【第10层】底部... 你看到了光"
    };

    // 固定剧情纸条（每层一个）
    vector<string> floorNoteContents = {
        "这里曾经是邮局的地下档案室... 但档案都被搬走了",
        "我在这里藏了一些东西，但我不记得是什么了。记忆在消失。",
        "他们说我疯了，但我知道我没疯。我看到了那些影子。",
        "7319... 这个数字一直出现在我梦里。它是什么意思？",
        "邮局不是邮局，是入口。通往地下的入口。",
        "我看到他们往地下运东西，大箱子... 里面是什么？",
        "回声计划是真的。他们在地下建造了某种设施。",
        "我听到地下传来的声音... 像呼吸。它还在呼吸。",
        "如果你看到这张纸条，说明你已经走得太深了。不要继续。",
        "不要相信出口。它在那里等着你。永远不要相信出口。"
    };

    // 生成地图函数
    auto generateFloor = [&]() {
        // 清空地图
        for (int i = 0; i < MAP_H; ++i) {
            for (int j = 0; j < MAP_W; ++j) {
                map[i][j] = ' ';
            }
        }

        // 边界
        for (int i = 0; i < MAP_H; ++i) {
            for (int j = 0; j < MAP_W; ++j) {
                if (i == 0 || i == MAP_H - 1 || j == 0 || j == MAP_W - 1) {
                    map[i][j] = '#';
                }
            }
        }

        // 螺旋墙壁（从中心向外螺旋）
        int cx = MAP_W / 2;
        int cy = MAP_H / 2;
        int radius = 2;

        // 绘制螺旋
        for (int r = 2; r < 12; ++r) {
            int steps = r * 2;
            for (int s = 0; s < steps; ++s) {
                double angle = (double)s / steps * 3.14159 * 2 + r * 0.5;
                int wx = cx + (int)(r * cos(angle));
                int wy = cy + (int)(r * sin(angle));
                if (wx > 1 && wx < MAP_W - 1 && wy > 1 && wy < MAP_H - 1) {
                    // 随机留出空隙作为路径
                    if (rand() % 100 < 30) {
                        map[wy][wx] = ' ';
                    }
                    else {
                        map[wy][wx] = '#';
                    }
                }
            }
        }

        // 楼梯口（上下楼的位置）
        map[cy+1][cx+1] = 'U'; // Up/Down
        map[cy - 1][cx] = ' ';
        map[cy + 1][cx] = ' ';
        map[cy][cx - 1] = ' ';
        map[cy][cx + 1] = ' ';

        // 清空笔记和敌人
        notes.clear();
        enemies.clear();
        totalNotes = 0;

        // 生成固定纸条（在螺旋的特定位置）
        int noteX = cx + 6 + rand() % 8;
        int noteY = cy + 3 + rand() % 6;
        if (noteX > 1 && noteX < MAP_W - 1 && noteY > 1 && noteY < MAP_H - 1) {
            StairNote n;
            n.x = noteX;
            n.y = noteY;
            n.content = floorNoteContents[currentFloor - 1];
            n.isRead = false;
            n.symbol = 'N';
            notes.push_back(n);
            map[noteY][noteX] = 'N';
        }

        // 生成散落纸条（2-4个）
        int scatteredCount = 2 + rand() % 3;
        for (int i = 0; i < scatteredCount; ++i) {
            int sx, sy;
            int attempts = 0;
            do {
                sx = 3 + rand() % (MAP_W - 6);
                sy = 3 + rand() % (MAP_H - 6);
                attempts++;
            } while ((map[sy][sx] != ' ' || (sx == px && sy == py)) && attempts < 50);

            if (map[sy][sx] == ' ') {
                string content;
                int type = rand() % 6;
                switch (type) {
                case 0: content = "这里很冷... 真的很冷..."; break;
                case 1: content = "我听到脚步声在头顶。不，是在脚下。"; break;
                case 2: content = "他们关掉了灯。我什么都看不见。"; break;
                case 3: content = "墙上有字：'不要回头'"; break;
                case 4: content = "我不知道过了多久。时间在这里没有意义。"; break;
                case 5: content = "又一张纸条。我写了太多纸条了。"; break;
                }
                StairNote n;
                n.x = sx;
                n.y = sy;
                n.content = content;
                n.isRead = false;
                n.symbol = 'n';
                notes.push_back(n);
                map[sy][sx] = 'n';
            }
        }
        totalNotes = notes.size();

        // 生成敌人（根据楼层，越深越多）
        int enemyCount = 0;
        if (currentFloor >= 4 && currentFloor <= 6) enemyCount = 1;
        else if (currentFloor >= 7 && currentFloor <= 8) enemyCount = 2;
        else if (currentFloor >= 9) enemyCount = 3;

        for (int i = 0; i < enemyCount; ++i) {
            int ex, ey;
            int attempts = 0;
            do {
                ex = 3 + rand() % (MAP_W - 6);
                ey = 3 + rand() % (MAP_H - 6);
                attempts++;
            } while ((map[ey][ex] != ' ' || (ex == px && ey == py) ||
                abs(ex - cx) < 4 && abs(ey - cy) < 4) && attempts < 50);

            if (map[ey][ex] == ' ') {
                StairEnemy e;
                e.x = ex;
                e.y = ey;
                e.isActive = true;
                e.hp = 2 + rand() % 2;
                e.moveTimer = 0;
                e.symbol = 'M';
                enemies.push_back(e);
                map[ey][ex] = 'M';
            }
        }

        // 玩家初始位置在中心（不要覆盖楼梯符号' U '，渲染时单独显示玩家）
        px = cx;
        py = cy;
        // 保持 map 中的 'U' 以便玩家移开后楼梯仍可见
        };

    // 初始生成
    generateFloor();

    // 显示楼层主题
    clearScreen();
    setColor(14);
    cout << "╔══════════════════════════════════════════╗" << endl;
    cout << "║  " << floorThemes[currentFloor - 1];
    cout << string(max(0, 36 - (int)floorThemes[currentFloor - 1].length()), ' ') << "║" << endl;
    cout << "╚══════════════════════════════════════════╝" << endl;
    resetColor();
    waitAnyKey();

    // 主循环
    while (inStaircase) {
        clearScreen();

        // 标题和状态
        setColor(11);
        cout << "╔══════════════════════════════════════════╗" << endl;
        cout << "║      螺 旋 阶 梯  -  第 " << currentFloor << "/" << TOTAL_FLOORS << " 层";
        cout << string(max(0, 16 - (int)to_string(currentFloor).length()), ' ') << "║" << endl;
        cout << "╠══════════════════════════════════════════╣" << endl;
        setColor(7);
        cout << "║  生命: ";
        setColor(10);
        cout << hp << "/" << maxHp;
        resetColor();
        cout << "    纸条: " << readCount << "/" << totalNotes;
        cout << "    怪物: " << enemies.size();
        cout << string(10, ' ') << "║" << endl;
        cout << "╚══════════════════════════════════════════╝" << endl;

        // 渲染地图
        cout << "   ";
        for (int j = 0; j < MAP_W; j += 2) {
            cout << (j / 2) % 10;
        }
        cout << endl;

        for (int i = 0; i < MAP_H; ++i) {
            cout << setw(2) << i % 10 << " ";
            for (int j = 0; j < MAP_W; ++j) {
                bool rendered = false;

                // 玩家
                if (i == py && j == px) {
                    setColor(10);
                    cout << 'H';
                    resetColor();
                    continue;
                }

                // 敌人
                for (const auto& e : enemies) {
                    if (e.isActive && e.x == j && e.y == i) {
                        setColor(12);
                        cout << e.symbol;
                        resetColor();
                        rendered = true;
                        break;
                    }
                }
                if (rendered) continue;

                // 纸条
                for (const auto& n : notes) {
                    if (n.x == j && n.y == i) {
                        if (n.isRead) {
                            setColor(8);
                            cout << '.';
                            resetColor();
                        }
                        else {
                            setColor(14);
                            cout << n.symbol;
                            resetColor();
                        }
                        rendered = true;
                        break;
                    }
                }
                if (rendered) continue;

                // 地图元素
                char cell = map[i][j];
                if (cell == '#') {
                    setColor(8);
                    cout << '#';
                    resetColor();
                }
                else if (cell == 'U') {
                    setColor(11);
                    cout << 'U';
                    resetColor();
                }
                else if (cell == ' ') {
                    cout << ' ';
                }
                else {
                    cout << cell;
                }
            }
            cout << endl;
        }

        // 底部信息
        setColor(7);
        cout << "\n  [WASD] 移动  [E] 阅读纸条  [U] 上下楼梯  [Q] 状态" << endl;
        cout << "  找到楼梯口(U)前往下一层 | 到达第10层可离开" << endl;

        // 当前楼层提示
        if (currentFloor % 2 == 0) {
            cout << "  [微弱的光从上方透下来...]" << endl;
        }
        else {
            cout << "  [黑暗中有水滴的声音...]" << endl;
        }

        // 靠近敌人的警告
        bool nearEnemy = false;
        for (const auto& e : enemies) {
            if (e.isActive && abs(e.x - px) + abs(e.y - py) <= 2) {
                nearEnemy = true;
                break;
            }
        }
        if (nearEnemy) {
            setColor(12);
            cout << "  [警告] 有东西在附近移动！" << endl;
            resetColor();
        }

        // 输入处理
        char c = _getch();
        int nx = px, ny = py;
        bool moved = false;

        if (c == 'w' || c == 'W') { ny--; moved = true; }
        else if (c == 's' || c == 'S') { ny++; moved = true; }
        else if (c == 'a' || c == 'A') { nx--; moved = true; }
        else if (c == 'd' || c == 'D') { nx++; moved = true; }
        else if (c == 'e' || c == 'E') {
            // 阅读纸条
            bool found = false;
            for (auto& note : notes) {
                if (abs(note.x - px) <= 1 && abs(note.y - py) <= 1 && !note.isRead) {
                    note.isRead = true;
                    readCount++;
                    found = true;
                    clearScreen();
                    setColor(14);
                    cout << "╔══════════════════════════════════════════╗" << endl;
                    cout << "║        [纸条内容]                       ║" << endl;
                    cout << "╠══════════════════════════════════════════╣" << endl;
                    setColor(7);
                    cout << "║  " << note.content;
                    cout << string(max(0, 36 - (int)note.content.length()), ' ') << "║" << endl;
                    cout << "╚══════════════════════════════════════════╝" << endl;
                    resetColor();
                    waitAnyKey();
                    break;
                }
            }
            if (!found) {
                setColor(8);
                cout << "\n  [这里没有可读的纸条]";
                resetColor();
                delay(300);
            }
            continue;
        }
        else if (c == 'u' || c == 'U') {
            // 上下楼梯（必须在中心位置）
            if (abs(px - MAP_W / 2) <= 1 && abs(py - MAP_H / 2) <= 1) {
                if (currentFloor < TOTAL_FLOORS) {
                    currentFloor++;
                    setColor(11);
                    cout << "\n  [向下走了一层...]";
                    resetColor();
                    delay(500);

                    // 检查是否到达第10层
                    if (currentFloor == TOTAL_FLOORS) {
                        clearScreen();
                        setColor(14);
                        typewriter("╔══════════════════════════════════════════╗", 10);
                        typewriter("║     你到达了阶梯的底部！               ║", 10);
                        typewriter("║     前方有一扇门，门上写着：           ║", 10);
                        typewriter("║     '它在等你'                         ║", 10);
                        typewriter("╚══════════════════════════════════════════╝", 10);
                        resetColor();
                        waitAnyKey();

                        // 可以离开邮局了
                        inStaircase = false;
                        break;
                    }

                    generateFloor();
                    // 显示新楼层主题
                    clearScreen();
                    setColor(14);
                    cout << "╔══════════════════════════════════════════╗" << endl;
                    cout << "║  " << floorThemes[currentFloor - 1];
                    cout << string(max(0, 36 - (int)floorThemes[currentFloor - 1].length()), ' ') << "║" << endl;
                    cout << "╚══════════════════════════════════════════╝" << endl;
                    resetColor();
                    waitAnyKey();
                }
                else {
                    setColor(8);
                    cout << "\n  [已经是最底层了]";
                    resetColor();
                    delay(300);
                }
            }
            else {
                setColor(12);
                cout << "\n  [需要走到楼梯口(U)才能上下楼]";
                resetColor();
                delay(300);
            }
            continue;
        }
        else if (c == 'q' || c == 'Q') {
            // 状态信息
            clearScreen();
            setColor(11);
            cout << "╔══════════════════════════════════════════╗" << endl;
            cout << "║           状 态 信 息                   ║" << endl;
            cout << "╠══════════════════════════════════════════╣" << endl;
            setColor(7);
            cout << "║  当前楼层: " << currentFloor << "/" << TOTAL_FLOORS << string(22, ' ') << "║" << endl;
            cout << "║  生命值: " << hp << "/" << maxHp << string(23, ' ') << "║" << endl;
            cout << "║  已读纸条: " << readCount << "/" << totalNotes << string(21, ' ') << "║" << endl;
            cout << "║  剩余怪物: " << enemies.size() << string(22, ' ') << "║" << endl;
            cout << "║  位置: (" << px << "," << py << ")" << string(24, ' ') << "║" << endl;
            cout << "╚══════════════════════════════════════════╝" << endl;
            resetColor();
            waitAnyKey();
            continue;
        }

        // 移动
        if (moved) {
            if (nx > 0 && nx < MAP_W - 1 && ny > 0 && ny < MAP_H - 1) {
                char target = map[ny][nx];
                // 检查是否有敌人在目标位置
                bool enemyThere = false;
                for (const auto& e : enemies) {
                    if (e.isActive && e.x == nx && e.y == ny) {
                        enemyThere = true;
                        break;
                    }
                }

                if (target != '#' && !enemyThere) {
                    map[py][px] = ' ';
                    px = nx;
                    py = ny;
                    map[py][px] = 'H';
                }
            }
        }

        // 敌人AI移动
        if (damageCooldown > 0) damageCooldown--;

        for (auto& e : enemies) {
            if (!e.isActive) continue;

            e.moveTimer++;
            if (e.moveTimer % 3 == 0) {
                int dx = px - e.x;
                int dy = py - e.y;
                int dist = abs(dx) + abs(dy);

                if (dist < 10) {
                    // 追踪玩家
                    vector<pair<int, int>> dirs;
                    if (abs(dx) >= abs(dy)) {
                        dirs = { {dx > 0 ? 1 : -1, 0}, {0, dy > 0 ? 1 : -1}, {0, dy > 0 ? -1 : 1} };
                    }
                    else {
                        dirs = { {0, dy > 0 ? 1 : -1}, {dx > 0 ? 1 : -1, 0}, {dx > 0 ? -1 : 1, 0} };
                    }

                    for (const auto& dir : dirs) {
                        int newX = e.x + dir.first;
                        int newY = e.y + dir.second;
                        if (newX > 1 && newX < MAP_W - 1 && newY > 1 && newY < MAP_H - 1) {
                            if (map[newY][newX] != '#' && !(newX == px && newY == py)) {
                                bool overlap = false;
                                for (const auto& other : enemies) {
                                    if (&other != &e && other.isActive && other.x == newX && other.y == newY) {
                                        overlap = true;
                                        break;
                                    }
                                }
                                if (!overlap) {
                                    map[e.y][e.x] = ' ';
                                    e.x = newX;
                                    e.y = newY;
                                    map[e.y][e.x] = e.symbol;
                                    break;
                                }
                            }
                        }
                    }
                }

                // 攻击玩家
                if (abs(e.x - px) + abs(e.y - py) <= 1 && damageCooldown <= 0) {
                    hp -= 10;
                    damageCooldown = 15;
                    setColor(12);
                    cout << "\n  [!!] 被怪物攻击！ (-10 HP)";
                    resetColor();
                    delay(200);

                    if (hp <= 0) {
                        setColor(12);
                        typewriter("\n  [游戏结束] 你倒在了螺旋阶梯上...");
                        resetColor();
                        waitAnyKey();
                        return;
                    }
                }
            }
        }

        // 清除死亡敌人
        enemies.erase(remove_if(enemies.begin(), enemies.end(),
            [](const StairEnemy& e) { return !e.isActive; }), enemies.end());

        // 随机事件
        if (rand() % 100 < 2) {
            setColor(12);
            cout << "\n  [远处传来低语声...]";
            resetColor();
            delay(200);
        }
    }

    // 离开螺旋阶梯
    clearScreen();
    setColor(14);
    typewriter("╔══════════════════════════════════════════╗", 10);
    typewriter("║     你推开了底部的门...                 ║", 10);
    typewriter("║     阳光刺眼，你回到了城市街道。       ║", 10);
    typewriter("║     但你心里知道——                     ║", 10);
    typewriter("║     有些东西已经不一样了。              ║", 10);
    typewriter("╚══════════════════════════════════════════╝", 10);
    resetColor();

    gameState.hasFoundClue = true;
    setColor(13);
    typewriter("\n[剧情更新] 你在螺旋阶梯中发现了重要信息：");
    typewriter("- 回声计划在地下建有设施");
    typewriter("- 7319 是通往真相的密码");
    typewriter("- 不要相信出口... 但你已经出来了");
    resetColor();
    waitAnyKey();
}

void postOfficeScene() {
    clearScreen();
    setColor(11);
    typewriter("=== 邮局内部 ===", 30);
    setColor(7);
    typewriter("\n你推开了邮局的门...");
    typewriter("门在你身后砰地一声关上了！");
    delay(500);

    setColor(12);
    typewriter("\n[警告] 门被锁死了！");
    typewriter("[检测到大量移动物体...]");
    resetColor();
    waitAnyKey();

    // ========== 第一阶段：弹幕攻击 ==========
    const int ROOM_W = 40;
    const int ROOM_H = 20;

    vector<vector<char>> room(ROOM_H, vector<char>(ROOM_W, ' '));

    // 房间边界
    for (int i = 0; i < ROOM_H; ++i) {
        for (int j = 0; j < ROOM_W; ++j) {
            if (i == 0 || i == ROOM_H - 1 || j == 0 || j == ROOM_W - 1) {
                room[i][j] = '#';
            }
        }
    }

    // 柜台（玩家可以躲在后面）
    for (int j = 5; j < 15; ++j) {
        room[14][j] = '=';
    }
    room[14][10] = ' '; // 柜台缺口

    // 书架（障碍物）
    vector<pair<int, int>> shelves = {
        {25, 3}, {25, 4}, {25, 5}, {25, 6},
        {30, 8}, {30, 9}, {30, 10}, {30, 11},
        {20, 12}, {20, 13}, {20, 14}, {20, 15}
    };
    for (auto& s : shelves) {
        if (s.first < ROOM_W && s.second < ROOM_H) {
            room[s.second][s.first] = '#';
        }
    }

    // 玩家初始位置
    int px = 20, py = 10;
    int hp = 100;
    int maxHp = 100;
    bool inPostOffice = true;
    bool phase1Complete = false;
    int bulletTimer = 0;
    int fireTimer = 0;
    int damageCooldown = 0;

    // 弹幕列表
    vector<MailBullet> bullets;
    vector<FireParticle> fires;

    // 得分/进度
    int dodgedCount = 0;
    const int DODGE_NEEDED = 50;

    // 生成弹幕函数
    auto spawnBulletWave = [&]() {
        int count = 2 + rand() % 4;
        for (int i = 0; i < count; ++i) {
            MailBullet b;
            b.isActive = true;
            b.symbol = (rand() % 2 == 0) ? 'B' : 'L'; // Book 或 Letter

            // 从边缘生成
            int side = rand() % 4;
            switch (side) {
            case 0: // 上
                b.x = 1 + rand() % (ROOM_W - 2);
                b.y = 1;
                b.vy = 1;
                b.vx = (rand() % 3) - 1;
                break;
            case 1: // 下
                b.x = 1 + rand() % (ROOM_W - 2);
                b.y = ROOM_H - 2;
                b.vy = -1;
                b.vx = (rand() % 3) - 1;
                break;
            case 2: // 左
                b.x = 1;
                b.y = 1 + rand() % (ROOM_H - 2);
                b.vx = 1;
                b.vy = (rand() % 3) - 1;
                break;
            case 3: // 右
                b.x = ROOM_W - 2;
                b.y = 1 + rand() % (ROOM_H - 2);
                b.vx = -1;
                b.vy = (rand() % 3) - 1;
                break;
            }
            bullets.push_back(b);
        }
        };

    // 初始生成一些火焰粒子
    for (int i = 0; i < 15; ++i) {
        FireParticle f;
        f.x = 5 + rand() % 30;
        f.y = 5 + rand() % 10;
        f.life = 20 + rand() % 40;
        f.maxLife = f.life;
        f.symbol = (rand() % 3 == 0) ? '*' : (rand() % 2 == 0 ? '^' : '~');
        fires.push_back(f);
    }

    // 第一阶段主循环
    while (inPostOffice && !phase1Complete) {
        clearScreen();

        // 标题和状态栏
        setColor(12);
        cout << "╔══════════════════════════════════════════╗" << endl;
        cout << "║        邮局 - 弹幕攻击                  ║" << endl;
        cout << "╠══════════════════════════════════════════╣" << endl;
        setColor(7);
        cout << "║  生命: ";
        setColor(10);
        cout << hp << "/" << maxHp;
        resetColor();
        cout << "    躲闪: " << dodgedCount << "/" << DODGE_NEEDED;
        cout << "    火焰: " << fires.size() << " 处";
        cout << string(10, ' ') << "║" << endl;
        cout << "╚══════════════════════════════════════════╝" << endl;

        // 渲染
        for (int i = 0; i < ROOM_H; ++i) {
            cout << "  ";
            for (int j = 0; j < ROOM_W; ++j) {
                bool rendered = false;

                // 玩家
                if (i == py && j == px) {
                    setColor(10);
                    cout << 'H';
                    resetColor();
                    continue;
                }

                // 弹幕
                for (const auto& b : bullets) {
                    if (b.isActive && b.x == j && b.y == i) {
                        setColor(14);
                        cout << b.symbol;
                        resetColor();
                        rendered = true;
                        break;
                    }
                }

                if (rendered) continue;

                // 火焰
                for (const auto& f : fires) {
                    if (f.x == j && f.y == i && f.life > 0) {
                        setColor(12);
                        cout << f.symbol;
                        resetColor();
                        rendered = true;
                        break;
                    }
                }

                if (rendered) continue;

                // 地图元素
                char cell = room[i][j];
                if (cell == '#') {
                    setColor(8);
                    cout << '#';
                    resetColor();
                }
                else if (cell == '=') {
                    setColor(11);
                    cout << '=';
                    resetColor();
                }
                else {
                    cout << ' ';
                }
            }
            cout << endl;
        }

        // 控制提示
        setColor(7);
        cout << "\n  [WASD] 移动  |  躲避飞来的书和邮件  |  进度: " << dodgedCount << "/" << DODGE_NEEDED << endl;

        // 输入
        char c = _getch();
        int nx = px, ny = py;
        if (c == 'w' || c == 'W') ny--;
        else if (c == 's' || c == 'S') ny++;
        else if (c == 'a' || c == 'A') nx--;
        else if (c == 'd' || c == 'D') nx++;

        if (nx > 0 && nx < ROOM_W - 1 && ny > 0 && ny < ROOM_H - 1) {
            if (room[ny][nx] != '#') {
                px = nx;
                py = ny;
            }
        }

        // 更新弹幕
        bulletTimer++;
        if (bulletTimer % 8 == 0) {
            spawnBulletWave();
        }

        // 更新子弹位置 + 碰撞检测
        for (auto& b : bullets) {
            if (!b.isActive) continue;

            b.x += b.vx;
            b.y += b.vy;

            // 边界反弹
            if (b.x <= 1 || b.x >= ROOM_W - 2) b.vx = -b.vx;
            if (b.y <= 1 || b.y >= ROOM_H - 2) b.vy = -b.vy;

            // 检测与玩家的碰撞
            if (b.x == px && b.y == py && damageCooldown <= 0) {
                hp -= 10;
                damageCooldown = 20;
                b.isActive = false;
                setColor(12);
                cout << "\n  [!!] 被击中了！ (-10 HP)";
                resetColor();
                delay(200);

                if (hp <= 0) {
                    setColor(12);
                    typewriter("\n  [游戏结束] 你被书和邮件掩埋了...");
                    resetColor();
                    waitAnyKey();
                    return;
                }
            }

            // 检测与障碍物的碰撞（子弹消失）
            if (b.y >= 0 && b.y < ROOM_H && b.x >= 0 && b.x < ROOM_W) {
                if (room[b.y][b.x] == '#') {
                    b.isActive = false;
                    dodgedCount++;
                    // 产生火花
                    FireParticle f;
                    f.x = b.x;
                    f.y = b.y;
                    f.life = 5 + rand() % 10;
                    f.maxLife = f.life;
                    f.symbol = '*';
                    fires.push_back(f);
                }
            }
        }

        // 清理失效子弹
        bullets.erase(remove_if(bullets.begin(), bullets.end(),
            [](const MailBullet& b) { return !b.isActive; }), bullets.end());

        // 更新火焰
        fireTimer++;
        for (auto& f : fires) {
            f.life--;
            if (rand() % 100 < 10) {
                f.x += (rand() % 3) - 1;
                f.y += (rand() % 3) - 1;
            }
            // 火焰扩散
            if (rand() % 100 < 5 && fireTimer % 10 == 0) {
                FireParticle newF;
                newF.x = f.x + (rand() % 3) - 1;
                newF.y = f.y + (rand() % 3) - 1;
                newF.life = 10 + rand() % 20;
                newF.maxLife = newF.life;
                newF.symbol = (rand() % 3 == 0) ? '*' : '^';
                if (newF.x > 0 && newF.x < ROOM_W - 1 && newF.y > 0 && newF.y < ROOM_H - 1) {
                    fires.push_back(newF);
                }
            }
        }
        fires.erase(remove_if(fires.begin(), fires.end(),
            [](const FireParticle& f) { return f.life <= 0; }), fires.end());

        // 火焰伤害
        if (damageCooldown > 0) damageCooldown--;

        // 检查是否靠近火焰
        for (const auto& f : fires) {
            if (f.life > 0 && abs(f.x - px) <= 1 && abs(f.y - py) <= 1 && damageCooldown <= 0) {
                hp -= 2;
                damageCooldown = 10;
                setColor(12);
                cout << "\n  [!!] 被火焰灼伤！ (-2 HP)";
                resetColor();
                delay(100);
                break;
            }
        }

        // 检查躲避进度
        if (dodgedCount >= DODGE_NEEDED) {
            phase1Complete = true;
            break;
        }

        // 自动增加一些躲避计数（让游戏不会卡死）
        if (dodgedCount < DODGE_NEEDED && rand() % 100 < 2) {
            dodgedCount++;
        }

        // 安全限制：避免无限循环
        if (hp <= 0) {
            setColor(12);
            typewriter("\n  [游戏结束] 你没能逃出火海...");
            resetColor();
            waitAnyKey();
            return;
        }
    }
    // ========== 过渡：发现螺旋阶梯 ==========
    clearScreen();
    setColor(14);
    typewriter("╔══════════════════════════════════════════╗", 10);
    typewriter("║     你艰难地穿过火海...                 ║", 10);
    typewriter("║     在邮局的深处，你发现了一个暗门！    ║", 10);
    typewriter("║     暗门通向一个...螺旋阶梯！           ║", 10);
    typewriter("╚══════════════════════════════════════════╝", 10);
    resetColor();
    waitAnyKey();

    // 进入螺旋阶梯地图
    spiralStaircaseScene();
}

// ============ 图书馆场景（改进版 - 更多书籍） ============

// ---------- 书籍结构 ----------
struct Book {
    string title;
    string author;
    vector<string> pages;
    int currentPage;
    int totalPages;
    char symbol;
    int x, y;
    bool isRead;
    bool isSpecial;
    string category;

    Book() : currentPage(0), totalPages(0), isRead(false), isSpecial(false) {}
};

// ---------- 实体（凝视者） ----------
struct Gazer {
    int x, y;
    char symbol;
    bool isActive;
    int gazeAngle;
    int gazeTimer;
    bool isStaring;
    int blinkTimer;
    bool isBlinking;

    Gazer() : isActive(false), gazeAngle(1), gazeTimer(0), isStaring(false), blinkTimer(0), isBlinking(false) {}
};

// ---------- 图书馆主场景 ----------
void libraryScene() {
    clearScreen();
    setColor(11);
    typewriter("╔══════════════════════════════════════════╗", 10);
    typewriter("║             图 书 馆                    ║", 10);
    typewriter("║    \"知识的殿堂，也是遗忘的迷宫\"        ║", 10);
    typewriter("╚══════════════════════════════════════════╝", 10);
    resetColor();
    typewriter("\n你推开了图书馆沉重的木门...");
    typewriter("一股旧纸和灰尘的气息扑面而来。");
    typewriter("书架如同森林般密布，一眼望不到尽头。");

	clearScreen();
    cout << R"(====++==+++*++=-=...  : .---:--:--::----=:----..   :-  -=:.::::.................:::..  :.   ...::::.:.::.::::.:....  .  ..-++*
::----=-====++=++... .  .----=-----:------:::   =- .-:::::.::::.:....:...:......::.:..::  :   ...::::::::::.:::....  . ..=-+++
::-:-::-:::---::-... . ..::--=-:----------:   :  --::-:::..................:.:.:::::::::::: :.  .::.::::::::::...... . . .+=++
::::---------::::... . ....:-:--::-----::.  - .-====--::::::.::............:.:....:::::-::::= :   ::::-..::..:...... . .:.====
...::::::::::::::. . . .......:-:-:-:--:  :. :-------:::::...::... .............::::::::::::::: -  ..:.:::-::. :+:.. .....==-=
    .............  ... .-----..:--::--:  - :---==-----:::::...               .......::::::-::::: :  .:::..::..-====. ... .....
             =:..-..:. .====--:::-=-::  : -:-------=--::..   .:.           ...    .::::::::-::-::...  ..::..:::::::. .::::-:::
:.::::---------- ...=::++=++++++-.:-:  : ---------=:-.   :  ::::::::.:..:::..::  :   ..:::::::-::.:   ....:++++++===.::.:. -::
-==------:::::.-:  : ::-:-------#.:.  - ::--:----::.  - -:::::::::::.:.:::.:::::::- :   .::::::::....  .. *++=++++...: .  .-..
==========++=+==- .-===-+.+****+++..   :--:-:---:.  .=---.:::--::.::...:..::::::::.::= . .::::::::.. : ..==------:+..-::  .--=
.-=+.+.:====-:---  .:-:=#####**++=+. :-:::-:-:-. ..+-:-:-=::::....       ...:...::-:--:-.  .::::.::..  .==++++***=+:::..  .-:-
:+++::++=+--::-== ..-=:+++**+***=+:.  :.:---::. +.-:-=:---.:   -. .::--.  ::   ...:::::::.- .::.:.... ..::::::::::::.::.  :.=:
:...: ::- :.::=:= .:=:---=======--:...:::::::  :=-:-=--:. ..=---=---:--::-----:.  .::::::.=-  .::::- ....=====++====.::.  ::=:
.=::.+.:.   ...:+ .:=:=::::-::-:::.-:::....:. --:-----  .::-----::.......::-=-:::--  :-::::-= ...:---...............:::.  :=-=
..-:+*=-.:..-..:+ .:=:-            .::+++=#. -:::---   -=--::..  .:::.:-:   ...::::-- ..::::=. .=++*+:::...         :::.  :===
%:..:*=-+..:...-= .:=:=---------::.- -+==-+: .:-::: +-:---. ..-+++-=:=.=+==-:.  .::::+: :.:::  .---=.. :.-::::::.:..::-.  .-=.
#+:..*=++:.-:. :+..-=:=**+***++++= :::-::::+:.::-: :----  :::--=..... ....:=-:::: .:::.= :::.: --=+++:.: +##########::-:  .:.=
.+.:. ..:. ..-::+..-+:=:-*=-=:.:-. .=::::..-:-::. =---: .--:::  ::*=:+:-+.:  ..::.- ::::. .::: :---=++:. :**.+:+-:=*::-:  ::.:
.*.:+=+-=.:::=+:=..:+:++-=+++:-== ..=       :=--. --=. -::: -:::=....  ..:=::-  :::+ .::: *=+*.       .. :::-.:--:..:.-:  : -.
+:.-.++=+.-===.=+..-+:+.-#**#+=#*+ .=::::... .-:=--:: ::: -:::  .=+=:--===. .:::...:= ..= -==:.:-..   .. = +*+=++--:::-:  :.*.
..::.=-.-==++= -+..-+:==+++++==--=..=::.:.- ---:..+* =:: ::= -:. ..=::-:.  .:- ::: .:..=+..---. ..  . .: ===-====++*.:-:  ::+%
-.*+#:*#-#- .:--=..-+:+:+-.=:+++==.:=-:::.= -::::.-- -. :: +: =:. .:--:.  :.:.:-.:: .=:=--===+- -=:-:+.: = :---:*=++::-:. ::*%
:.+%:-:+:==- .-:*..-+:==**%.=++:-+.:=:::..= -**=.:...=*-: - +:.:..:-..:-. :: : :=.: =+-..: +**-.==-=.:.-.+.=*=+=*+%=::-:. .-=-
.=#:+:::=+-+=+--*..-*-+++#.  -+==-.:==---:= =:.: :. .-=-== : : : :.:....: .=.=... =.==: .- :++-.:-=-:=.-.+=::.+=*==+:.-:. --.#
:*:*:*=+==:=.=::+..=*=++==-::--=-+.:====-:=.=:-..+: =-::-:= -* ::....... : =: +.-::--+.--- -::-.-+-*=*.-.=======++++::-:. -:+=
=*%**-+#*+***+*:+.:=*+=++:==:-=+-..:++==---.=-=:.+=.==...-:+-.   .: .....=--:..-::.-:=.=+- :.*-.:-::--:-.+-*..==:*%.-:-:. :.-.
::%##=*#--:+-.:-*.:=*++-+-*==-:.=+.:+++=---.-++:.==.+=.- .::::.-.=:.    .:= -:-::=-::-.=+- +*+-.-=*#+*:=.+-=+#*====+-:-:. :.=*
+:#--#*-=*:--=++*::+*+###*-++=.+=*::+*+=#=-.-:+:.=+.++.= -:. :-:-........::.=....=-::=:=*-.+:=-..*#**%:=.*%%*-%:++*#-.-:..::++
-.%=#=-*=.=#*+:*+::+***+++++====-*::+++*==-.===-.+:.==.+.:::.:.:..::::::: =..::..+=::*:=--.-==-::*-:+#-=.+=++++*****-:-:..:.+#
--=%++%*-:=--:+**::=**#=*#*+#+=#.*::+*#+#=:.=**=.#-.=+:*.:::.-:: .:.::....-:-=:::*=:---=*-.*+#-:+=##+#-=:=#**====*=--:-:..:=-:
#+=++++::-#-==#.#:==**+=-*=+==*=+*:-+#**+*-.=+=+:**:+*:*.--:.=--. :.::=:=:=-=--::++:-*-=#-:===-:+##+%.-=:+**%%%+#+**=:-::.:-%=
=+=*+#**#%=-++#.*:==**=++:*++=-=-#-:+*.%*#-.=*#+:**:+*:#.:=-:=-=::...:...-===*::-*+:=%-+*-:***--**##%#-=:*--::-:--.:-:-.: ::+#
*#**++=====-=-=-+:==*+==-=--=-+::*-=--+=-=.-.::+:+#=.%+.==::-*=:  ...:.....=+.+=::=-*:-*+--***:.*####::=.+=+=++=++*+::-:. :-=#
#.+=:.-.*+:+*-=:: .-..:-+:-====:.*==::%#-=== --=-.=*.**=-= -++=:+:*++++..::::=.-- = *-++=.-::.--:-*%.:-=+=#*+#=+#=+=...*: .:..
%-%%==.**##-*+=:##*#----=*+:===+=+==:===+++=.*+*= :--+===*=..:-=.*-=@@=:+..-.--+.- -:.:-+.++--.+*+-=:. :=-:--:.+%*..::-+**#:-.
. .     =%#+*-:=+=== .+**=+=-+=%%+*+:**=##=- ----.---*+ +- ..+:.*..:==::..*..+=.*-*+ :-- ::::::=*++--: :=**=-.==::-:  :::::..+
:::==--=-++=#+-==+**..+-+:-%-%+#%**= ++--:-::.:--+:=-=+ --. .-*+:--=@@=:-=:#-==-+=*=+ * -::.. .:-::.:. =+*=:*=-*.=::-  :::::-.
=-=--==--+-=*==+**.*..+++:-#=#+=+=-.. -=:::::= ** -*.:=:--   :.:==-*==+-*--.#-::+++*: +- -:.:...::::: .:::==#-*=:#:--  =-=*#.:
.+=:+=.=: += *+*#*.+..***:.:-::===::. .::::+.=:#+ =+-++.::  +:.-=--##+%-==-:.:.:=+-*=.+:.---# =-:...  ..::::.::.:::--  =-=+*.-
-#*=#*#:%+*#**=#%#*=  :::--=--.::....-  =#-- =#+*-=*-:=.-. #.-=+---+  *-=%%== +.%=:*+.=+-***- -:##: :........::::...:  .=-+=.-
++*-#*+=#=-%==.-::.:..-----......===  %:-++= .++*.:+-:= :.* ..+--::-..=::..::.. -=.+*.=-:***= +--=:=: :=-.......::.........=..
=*+#=%=#+-:.-.:=---::  ........-:**-..:-+++---.++.-*=:=.% :::+===::--:--:---=:.  #.=* =*.*##=:+**#-:- .++=........ .  ....:...
*-==:::..:--:--:...... ....:-=**=:==  -#+++=.=:==.:==:: . ..:+::.=:.:-:#=:--=+-= : -- =*.+=#::++.:-:- -=.:==:-......   .......
.:.::::::::...........-  ==-+-:=++==. --+*=-.= ==.-+=.@  -=+*==--%:::--%=:-==#==:. #= -*.+=*:.=+-:+.- .=--+.:-=--  :..........
.-:--:............-==  =#+-:=====++- .:*+*+-.- ==.-:-    ==*+=--:.. ...::.-=+++++- :. :+.++-:.+=--::-.==-=-=-=:.-=-  ---. . .
:............ --=.==-  =:::==+*:+=+=.=-#+#+:.-.=-. %: .=-+:**++====.   ====++***++--  +=.==::.+=--+:===-=**:----..--  --:=:-
......... --==++===-. .-+=#+++-=*#=-..-=+==: :=::  =:..-+*:*+++====----=====+++*+=-*  =- =-=:.====-::.==+=:*==+-=::.  .--=-:--
......---=-+===--.-=-  ==:=-..: :==-..:+===:..:::   -: :++-*****++++***++*****+:=::.. :  -:.--==..=::.-=---==+==.::-  :-.::-=:
...-===+====::.:==+=.  .:-+--==-==--..-===*:..:%.  :--:-=+=-------:+.:*------====*===--  *@+..=-=++::.-=-....-:.:- .  .----..:
..--==++=-:.:====-=+:  .-##+==-:=%*-..-----:..*@. . -==+=+=+=---+-#*..+##*---===+-+=-=:  %%*. --=*+::.-=-+-+--+++:::   +#-::=-
======:..-===-=+#++=-. .-:..  .  ==-..-.  =:..==.:. ::-=.-==---:-=**::*#*+*-===+=:--::.: %#-. ::+=+:..---+=+:==#+.-.  :+#%*=--
-=--..-=-===+--*=-===..-+:=+=++:=#-=..:=:-:. .: =-:==:+*+----:::-=*%::***=+:::-==++*+=-::%::  :=+-::. -*---=+**-*=-. :-+++-:--
:..-=-+--**=+==+====:. --=%%*#*%*=-+..-=:-=   =#....::--::::::.:=+*:==-##+=:::::--=--::..+++  :.+-::  ----.=--==-:-:  -+++-++=
=--=--+=+**+=+=+#==+:. :-+=#*#*%++-+..:=%=...+*:-=-==-=+-=--:::+=*%---:-#++:::--=+-*+++==.=.+ ..=#=   --:-:::*=:*.::..-+++:-=+
=-==+=*--#-+:-::===+-. :=+--==+*:=-+...+@*  ..*..-=-==++=-:----=:-=::-:-.:::::--==+#+====*.=...--%*   -=-==+=:==*.:: .-=+=:+=*)";
	Sleep(2000);
    clearScreen();
    typewriter("尽头...在哪？");
    Sleep(1000);
	setColor(12);
    cout << "你永远找不到一切的真相";
    Sleep(300);
    clearScreen();
	resetColor();
    
    waitAnyKey();

    // ---------- 地图参数 ----------
    const int MAP_W = 50;
    const int MAP_H = 25;
    vector<vector<char>> map(MAP_H, vector<char>(MAP_W, ' '));

    // ---------- 构建地图 ----------
    // 边界
    for (int i = 0; i < MAP_H; ++i) {
        for (int j = 0; j < MAP_W; ++j) {
            if (i == 0 || i == MAP_H - 1 || j == 0 || j == MAP_W - 1) {
                map[i][j] = '#';
            }
        }
    }

    // 使用迷宫算法生成可通行的书架布局（递归回溯法，格子为奇数坐标）
    // 先把内部填充为书架
    for (int i = 1; i < MAP_H - 1; ++i) {
        for (int j = 1; j < MAP_W - 1; ++j) {
            map[i][j] = '#';
        }
    }

    // 迷宫起点（选奇数坐标，避开边界）
    int sx = 3, sy = 3;
    if (sx >= MAP_W - 1) sx = 1;
    if (sy >= MAP_H - 1) sy = 1;

    struct Cell { int x, y; };
    vector<Cell> stack;
    stack.push_back({ sx, sy });
    map[sy][sx] = ' ';

    const int dirs[4][2] = { {0,2},{2,0},{0,-2},{-2,0} };

    while (!stack.empty()) {
        Cell cur = stack.back();
        // 收集未访问的邻居（两格之外）
        vector<Cell> neighbors;
        for (int d = 0; d < 4; ++d) {
            int nx = cur.x + dirs[d][0];
            int ny = cur.y + dirs[d][1];
            if (nx > 0 && nx < MAP_W - 1 && ny > 0 && ny < MAP_H - 1) {
                if (map[ny][nx] == '#') {
                    neighbors.push_back({ nx, ny });
                }
            }
        }

        if (!neighbors.empty()) {
            Cell n = neighbors[rand() % neighbors.size()];
            // 打通中间格
            int mx = (cur.x + n.x) / 2;
            int my = (cur.y + n.y) / 2;
            map[my][mx] = ' ';
            map[n.y][n.x] = ' ';
            stack.push_back(n);
        } else {
            stack.pop_back();
        }
    }

    // 在入口附近留出更宽的通道
    for (int y = max(1, MAP_H/2 - 2); y <= min(MAP_H-2, MAP_H/2 + 2); ++y) {
        for (int x = 1; x <= 4; ++x) {
            map[y][x] = ' ';
        }
    }

    // ---------- 20本书籍数据（世界观揭示） ----------
    vector<Book> books;

    // 书籍1：历史档案
    Book b1;
    b1.title = "城市地下设施历史档案";
    b1.author = "市政档案局·机密";
    b1.symbol = '1';
    b1.x = 5; b1.y = 4;
    b1.category = "档案";
    b1.pages = {
        "【第1页·机密】\n档案编号：CITY-UNDER-07\n\n1973年，市政府启动'深层地下\n设施建设计划'，代号'回声'。",
        "【第2页·机密】\n\n第一阶段工程于1975年完成，\n建设了12个地下站点，深度\n在20-80米之间。",
        "【第3页·机密】\n\n1978年，工程在第7号站点\n发现异常地质结构。\n检测到持续的低频声波。",
        "【第4页·机密】\n\n1980年，工程队全部更换。\n原工程人员被调往'其他项目'。",
        "【第5页·机密】\n\n1986年7月3日19时前后，总工程师被发现死在宿舍中，四日后安全顾问感染未知病毒死亡\n其余工人被隔离21天",
        "【第6页·机密】\n\n工人因为隔离环境问题接连暴毙，医生也基本精神失常\n随后，本市最大医院宣布关闭",
        "【第7页·机密】\n\n我们发现本市的地质与时间出现了严重问题\n甚至出现了没有任何痕迹的人口失踪现象。"
    };
    b1.totalPages = b1.pages.size();
    b1.isRead = false;
    b1.isSpecial = true;
    books.push_back(b1);

    // 书籍2：失踪者名单
    Book b2;
    b2.title = "未解失踪案件记录";
    b2.author = "市警局档案科";
    b2.symbol = '2';
    b2.x = 14; b2.y = 4;
    b2.category = "档案";
    b2.pages = {
        "【第1页】\n失踪案件 #0047\n\n姓名：张xx\n年龄：23岁\n职业：市立医院实习医生",
        "【第2页】\n\n最后出现：2025年10月31日\n同行人说：'他去了地下室，\n说听到有人在叫他。'",
        "【第3页】\n\n失踪案件 #0072\n\n姓名：李xx\n年龄：58岁\n职业：邮局退休员工",
        "【第4页】\n\n据邻居描述：\n'她每晚都写信，\n但地址都是同一个：地下。'",
        "【第5页】\n\n失踪案件 #0098\n\n姓名：王xx\n年龄：35岁\n职业：自由职业者",
        "【第6页】\n\n我们没有发现任何线索，最后一次目击是2025年11月5日"
    };
    b2.totalPages = b2.pages.size();
    b2.isRead = false;
    b2.isSpecial = true;
    books.push_back(b2);

    // 书籍3：科研日志
    Book b3;
    b3.title = "声波异常研究日志";
    b3.author = "Dr. E. · 回声计划";
    b3.symbol = '3';
    b3.x = 22; b3.y = 4;
    b3.category = "研究";
    b3.pages = {
        "【第1页】\n\n日志 #001\n\n我发现城市下方存在一种\n持续的低频振动。\n频率：约7.83Hz。",
        "【第2页】\n\n日志 #007\n\n7.83Hz... 这是舒曼共振的频率。\n但震源不在大气层。\n它来自地下。",
        "【第3页】\n\n日志 #013\n\n我尝试用声波设备记录。\n录音中除了噪声，\n还有... 类似呼吸的声音。",
        "【第4页】\n\n日志 #019\n\n它 在 呼 吸\n它 在 等 待\n它 在 倾 听",
        "【第5页】\n\n日志 #020\n\n我听到了它的声音。\n它在呼唤我的名字。",
        "【第6页】\n\n日志 #021\n\n它在与我对话。\n它知道我的名字。",
        "【第7页】\n\n日志 #022\n\n我开始大量脱发\n我的牙龈也开始极易流血",
        "【第8页】\n\n日志 #023\n\n我无法离开实验室。\n每当我试图离开，\n我就会听到它的呼唤。",
        "【第9页】\n\n日志 #024\n\n实验室里的人最近精神都极度反常。会写下古怪的东西。\n还会莫名对话。",
        "【第10页】\n\n日志 #028\n\n我撕掉了前面的日志，但是那些古怪的几页，在深夜又出现了。\n我放弃了",
        "【第11页】\n\n日志 #035\n\n我开始怀疑自己的 sanity。\n我听到的声音越来越清晰。\n它在告诉我一些事情。",
        "【第12页】\n\n日志 #042\n\n我们断网了，也没有午餐送来，我们只能喝水\n政府想要杀人灭口\n我们知道的太多了",
        "【第13页】\n\n日志 #043\n\n我开始看到它了。\n它在墙里，也在镜子里。\n它在看着我。",
		"【第14页】\n\n日志 #056\n\n你好好好好好好好好好好好。\n你在哪里\n你在哪里\n你在哪里\n你在哪里\n你在哪里\n你在哪里\n你在哪里\n你在哪里\n你在哪里\n你在哪里\n你在哪里\n你在哪里",
        "【第15页】\n\n日志 #059\n\n ����1ҳ����ǵ�7����ʩ���Ҵ��ߡ��U\n���ǲ�֪���һ����š� \nHIHIHIHIHIHIHIHIHIHIHIHIHIHIHIHIHIHIH",
        "【第xx页】\n\n？？？？?\n\n之后只有完全无法辨认的字迹"
    };
    b3.totalPages = b3.pages.size();
    b3.isRead = false;
    b3.isSpecial = true;
    books.push_back(b3);

    // 书籍4：精神病院记录
    Book b4;
    b4.title = "精神病院患者记录·特殊病例";
    b4.author = "市立精神病院";
    b4.symbol = '4';
    b4.x = 30; b4.y = 4;
    b4.category = "病例";
    b4.pages = {
        "【病例 #001】\n\n姓名：陈xx\n诊断：偏执型精神分裂\n\n主诉：'地下有声音。\n它们在模仿我说话。'",
        "【病例 #007】\n\n姓名：赵xx\n诊断：急性应激障碍\n\n主诉：'我看到墙里有东西。\n它在动。它在看我。'",
        "【病例 #019】\n\n姓名：刘x\n诊断：解离性身份障碍\n\n主诉：'我不是我。\n我是'它'的一部分。'",
        "【病例 #033】\n\n姓名：孙x\n诊断：未分类\n\n'患者反复画同一个符号。\n████████████'",
		"【病例 #047】\n\n姓名：周xx\n诊断：严重抑郁症\n\n主诉：'我听到地下的声音。\n它们在告诉我去地下。'",
		"【病例 #058】\n\n姓名：吴xx\n诊断：偏执型精神分裂\n\n主诉：'我的意识彻底混乱\n我完全无法控制自己'"
    };
    b4.totalPages = b4.pages.size();
    b4.isRead = false;
    b4.isSpecial = true;
    books.push_back(b4);

    // 书籍5：城市新闻
    Book b5;
    b5.title = "城市新闻·未刊稿合集";
    b5.author = "都市日报·调查部";
    b5.symbol = '5';
    b5.x = 40; b5.y = 4;
    b5.category = "新闻";
    b5.pages = {
        "【未刊稿 #01】\n\n标题：《深夜地铁站听到异常声音》\n\n多名乘客报告在末班车后\n听到站台下方传来低语声。",
        "【未刊稿 #02】\n\n标题：《医院停尸房监控故障》\n\n市立医院停尸房监控\n连续三天在同一时间失效。",
        "【未刊稿 #03】\n\n标题：《图书馆管理员集体辞职》\n\n市中心图书馆7名管理员\n在同一天提交辞职信。",
        "【未刊稿 #04】\n\n标题：《城市地下传来音乐声》\n\n多个街区居民报告在深夜\n听到地下传来管风琴声。",
        "【未刊稿 #05】\n\n标题：《神秘失踪事件》\n\n近期发生多起神秘失踪案件，警方已经介入，请市民不要恐慌",
        "【未刊稿 #06】\n\n标题：《地下设施异常》\n\n市地下设施出现不明异常，相关部门正在调查。可能会对市民生活造成影响。",
		"【未刊稿 #07】\n\n标题：《市民反映地下有低频震动》\n\n多名市民反映在夜间听到地下传来低频震动声，专家表示可能与地质活动有关，但不排除人为因素。",
        "【未刊稿 #08】\n\n标题：《列车站时钟异常》\n\n市列车站时钟出现异常，导致大量火车晚点/早到"
    };
    b5.totalPages = b5.pages.size();
    b5.isRead = false;
    b5.isSpecial = false;
    books.push_back(b5);

    // 书籍6：日记
    Book b6;
    b6.title = "无名者的日记";
    b6.author = "未知";
    b6.symbol = '6';
    b6.x = 6; b6.y = 7;
    b6.category = "日记";
    b6.pages = {
        "【10月15日】\n\n图书馆里的书越来越多了。\n但我没有买新书。\n它们是自己出现的。",
        "【10月20日】\n\n我看到了一个人。\n他坐在角落里看书。\n但我走过去时，那里只有空气。",
        "【10月25日】\n\n我今天借了一本书。\n回家后发现书页是空白的。\n但第二天再看，上面写满了字。",
        "【10月30日】\n\n我明白了。\n这座城市的地下，\n有另一座城市。",
        "【10月31日】\n\n我听到了它的声音。\n它在呼唤我的名字。",
		"【11月1日】\n\n我决定下去看看。\n也许，尽头就在地下。",
		"【11月2日】\n\n我下去了。\n地下的世界比我想象的还要大。\n但我感到一阵寒意。"
        "【11月3日】\n\n只有无尽的黑暗"
    };
    b6.totalPages = b6.pages.size();
    b6.isRead = false;
    b6.isSpecial = true;
    books.push_back(b6);

    // 书籍7：诗歌集
    Book b7;
    b7.title = "地底诗集·匿名";
    b7.author = "匿名投稿者";
    b7.symbol = '7';
    b7.x = 12; b7.y = 7;
    b7.category = "文学";
    b7.pages = {
        "【诗一首】\n\n《回声》\n\n我在井底呼喊，\n声音传回了我自己。\n那是我的声音吗？\n还是'它'学会了说话？",
        "【诗二首】\n\n《注视》\n\n墙上的眼睛，\n天花板上的眼睛，\n地板上的眼睛，\n你自己的眼睛。",
        "【诗三首】\n\n《沉睡》\n\n城市在沉睡，\n但地下有东西在醒来。\n它伸展着身体，\n城市在它的呼吸中颤抖。"
    };
    b7.totalPages = b7.pages.size();
    b7.isRead = false;
    b7.isSpecial = false;
    books.push_back(b7);

    // 书籍8：技术手册
    Book b8;
    b8.title = "高频声波发射器·技术手册";
    b8.author = "回声计划·技术部";
    b8.symbol = '8';
    b8.x = 18; b8.y = 7;
    b8.category = "技术";
    b8.pages = {
        "【设备规格】\n\n型号：ECHO-MK7\n频率范围：5-30 Hz\n功率：███ kW",
        "【操作说明】\n\n1. 启动设备\n2. 调至7.83Hz\n3. 等待███████\n4. 不要直视██████",
        "【事故记录】\n\n2025年10月31日\n\n操作员报告设备出现异常。\n屏幕上显示了一段文字。",
        "【故障记录】\n\n设备在运行时出现了异常频率波动。\n导致附近的电子设备失效。\n请勿尝试修复。",
        "【报废通知】\n\n所有设备已被下令销毁。\n但有一台被藏在了\n图书馆地下室的暗格中。"
    };
    b8.totalPages = b8.pages.size();
    b8.isRead = false;
    b8.isSpecial = true;
    books.push_back(b8);

    // 书籍9：绝望者的信
    Book b9;
    b9.title = "给未来的信";
    b9.author = "一位逝去者";
    b9.symbol = '9';
    b9.x = 24; b9.y = 7;
    b9.category = "书信";
    b9.pages = {
        "【致读到这封信的人】\n\n我是最后一批还清醒的人。\n'它'已经开始接管城市了。",
        "【关于'它'】\n\n'它'不是一种生物。\n'它'是一种频率。\n一种能从地下传播的\n集体意识。",
        "【关于逃跑】\n\n不要逃跑。\n'它'无处不在。\n唯一的出路是：\n与'它'同频。",
		"【关于生存】\n\n如果你还保留着自我意识，\n请尽量保持冷静。\n不要试图反抗。\n'它'会让你失去理智。",
        "【关于记忆】\n\n请记住，\n你是人类。\n你不是它\n它只会把你带入彻底的黑暗，融为一体",
        "【最后的忠告】\n\n我没什么可说的了\n记住这个数字：\n\n7 3 1 9"
    };
    b9.totalPages = b9.pages.size();
    b9.isRead = false;
    b9.isSpecial = true;
    books.push_back(b9);

    // 书籍10：儿童绘本
    Book b10;
    b10.title = "好孩子和地下世界";
    b10.author = "（损坏）";
    b10.symbol = '0';
    b10.x = 30; b10.y = 7;
    b10.category = "绘本";
    b10.pages = {
        "【第1页】\n\n小明的妈妈说：\n'不要去地下室哦。'\n但小明还是去了。",
        "【第2页】\n\n小明在地下室看到了一扇门。\n门上写着：\n'欢迎来到家。'",
        "【第3页】\n\n小明推开了门。\n里面很黑，很黑。\n但他听到了歌声。",
        "【第4页】\n\n里面有个很大的朋友\n小明和它招手\n但小明发现这大朋友很是调皮，把他的手变黑了",
        "【第5页】\n\n第二天，小明不见了。\n他的妈妈说：\n'他一定是去了好地方。'"
		"\n\n欢迎来到美丽的新世界"
    };
    b10.totalPages = b10.pages.size();
    b10.isRead = false;
    b10.isSpecial = true;
    books.push_back(b10);

    // 书籍11：地质调查报告
    Book b11;
    b11.title = "城市地质异常调查报告";
    b11.author = "地质调查局";
    b11.symbol = 'A';
    b11.x = 36; b11.y = 7;
    b11.category = "科学";
    b11.pages = {
        "【报告摘要】\n\n城市下方存在大量空洞结构。\n这些空洞并非天然形成。",
        "【第2页】\n\n空洞呈规则几何形状，\n疑似人工挖掘。\n但工程记录中并无相关记载。",
        "【第3页】\n\n在7号空洞检测到异常磁场。\n磁场频率为7.83Hz，\n与舒曼共振一致。",
        "【第4页】\n\n建议：██████████\n负责人：████████"
    };
    b11.totalPages = b11.pages.size();
    b11.isRead = false;
    b11.isSpecial = true;
    books.push_back(b11);

    // 书籍12：施工日记
    Book b12;
    b12.title = "地下工程第7号站点施工日记";
    b12.author = "工程队长·王xx";
    b12.symbol = 'B';
    b12.x = 42; b12.y = 7;
    b12.category = "日记";
    b12.pages = {
        "【第1页】\n\n1978年3月12日\n\n今天挖到了很硬的地层。\n镐头都断了。",
        "【第2页】\n\n1978年3月15日\n\n我们挖通了。\n里面是空的。\n有光。",
        "【第3页】\n\n1978年3月16日\n\n上级下令封存这个区域。\n他们说：'里面什么都没有。'\n但他们不敢看我。",
        "【第4页】\n\n1978年3月20日\n\n我辞职了。\n我看到了里面的东西。",
		"【第5页】\n\n1978年3月21日\n\n我发现这里的地质结构不对劲\n它们在移动\n我听到它们在呼唤我的名字",
        "【第6页】\n\n1978年3月22日\n\n我决定留下来看看。\n也许，这里隐藏着什么秘密。",
		"【第7页】\n\n1978年3月23日\n\n再见了，我的家人，我将永远留在这里。\n也许，我会成为它的一部分。",
		"【第8页】\n\n1978年3月24日\n\n不是吗？"
    };
    b12.totalPages = b12.pages.size();
    b12.isRead = false;
    b12.isSpecial = true;
    books.push_back(b12);

    // 书籍13：医生笔记
    Book b13;
    b13.title = "市立医院·夜间值班笔记";
    b13.author = "值班医生·匿名";
    b13.symbol = 'C';
    b13.x = 46; b13.y = 4;
    b13.category = "笔记";
    b13.pages = {
        "【第1页】\n\n2025年10月28日\n\n今晚太平间传来了声音。\n我以为听错了。",
        "【第2页】\n\n2025年10月29日\n\n又一个病人被送来了。\n他说：'它在地下。'\n然后他就死了。",
        "【第3页】\n\n2025年10月30日\n\n所有电子设备都在同一时间\n显示同一个符号。\n████████",
        "【第4页】\n\n2025年10月31日\n\n我要离开这里。\n但我不知道去哪里。"
    };
    b13.totalPages = b13.pages.size();
    b13.isRead = false;
    b13.isSpecial = true;
    books.push_back(b13);

    // 书籍14：旧报纸
    Book b14;
    b14.title = "城市晚报·历年合订本（剪报）";
    b14.author = "城市晚报社";
    b14.symbol = 'D';
    b14.x = 6; b14.y = 10;
    b14.category = "新闻";
    b14.pages = {
        "【剪报 #1】\n\n1975年4月3日\n\n标题：《市政府启动大型基建工程》\n\n内容：市政府宣布将建设\n城市地下综合管廊系统。",
        "【剪报 #2】\n\n1980年7月15日\n\n标题：《地下工程全线停工》\n\n内容：因'不可抗力因素'，\n所有地下工程暂停。",
        "【剪报 #3】\n\n1995年11月1日\n\n标题：《目击者称听到地下声音》\n\n多名市民报告从地下\n听到奇怪的嗡嗡声。",
        "【剪报 #4】\n\n2025年10月30日\n\n标题：《全部撤稿通知》\n\n本版内容因'技术原因'\n全部撤下。"
    };
    b14.totalPages = b14.pages.size();
    b14.isRead = false;
    b14.isSpecial = false;
    books.push_back(b14);

    // 书籍15：哲学著作
    Book b15;
    b15.title = "存在与虚无（批注版）";
    b15.author = "萨特·匿名批注";
    b15.symbol = 'E';
    b15.x = 16; b15.y = 10;
    b15.category = "哲学";
    b15.pages = {
        "【原版】\n\n'他人即地狱'\n\n——萨特",
        "【批注】\n\n但如果'他人'就是'它'呢？\n如果'它'就是你自己呢？",
        "【原版】\n\n'存在先于本质。'",
        "【批注】\n\n但'存在'本身，\n可能只是'它'的梦境。"
    };
    b15.totalPages = b15.pages.size();
    b15.isRead = false;
    b15.isSpecial = false;
    books.push_back(b15);

    // 书籍16：神秘学手册
    Book b16;
    b16.title = "低频共振与超自然现象";
    b16.author = "民间研究协会";
    b16.symbol = 'F';
    b16.x = 26; b16.y = 10;
    b16.category = "神秘";
    b16.pages = {
        "【第1章】\n\n7.83Hz是地球的共振频率。\n也是连接'另一侧'的桥梁。",
        "【第2章】\n\n人类大脑在7.83Hz下\n会产生theta波。\n这是容易被'入侵'的状态。",
        "【第3章】\n\n回声计划的目的：\n通过声波建立与地下实体的\n永久连接。",
        "【第4章】\n\n警告：连接一旦建立，\n将无法断开。"
    };
    b16.totalPages = b16.pages.size();
    b16.isRead = false;
    b16.isSpecial = true;
    books.push_back(b16);

    // 书籍17：儿童画册
    Book b17;
    b17.title = "我的秘密朋友";
    b17.author = "小美（7岁）";
    b17.symbol = 'G';
    b17.x = 36; b17.y = 10;
    b17.category = "绘本";
    b17.pages = {
        "【第1页】\n\n我叫小美。\n我有一个秘密朋友。\n他住在地下。",
        "【第2页】\n\n他每天晚上都来找我。\n他透过地板和我说话。\n他说：'下来玩吧。'",
        "【第3页】\n\n我告诉妈妈。\n她哭了。\n然后她开始给地板贴胶带。",
        "【第4页】\n\n我的朋友说：\n'没关系，我可以等。'\n'等你下来。'"
    };
    b17.totalPages = b17.pages.size();
    b17.isRead = false;
    b17.isSpecial = true;
    books.push_back(b17);

    // 书籍18：政府文件
    Book b18;
    b18.title = "关于地下设施封存的决议";
    b18.author = "市政府·绝密";
    b18.symbol = 'I';
    b18.x = 44; b18.y = 10;
    b18.category = "档案";
    b18.pages = {
        "【决议文件 #007】\n\n日期：1980年4月1日\n\n经研究决定，第7号地下设施\n即刻封存。",
        "【附件A】\n\n封存理由：'声波异常升级，\n已超出人类安全阈值。'",
        "【附件B】\n\n相关人员去向：\n全部调往回声计划███部门。",
        "【附件C】\n\n警告：任何人员不得\n以任何理由接近设施入口。"
    };
    b18.totalPages = b18.pages.size();
    b18.isRead = false;
    b18.isSpecial = true;
    books.push_back(b18);

    // 书籍19：幸存者手记
    Book b19;
    b19.title = "幸存者手记";
    b19.author = "（仅存）";
    b19.symbol = 'J';
    b19.x = 6; b19.y = 13;
    b19.category = "手记";
    b19.pages = {
        "【第1页】\n\n我是第7号设施的幸存者。\n他们不知道我还活着。",
        "【第2页】\n\n设施里有一个房间。\n墙壁是活的。\n它们会呼吸。",
        "【第3页】\n\n我听到了'它'的声音。\n'它'说：'来吧。'\n我说：'不。'",
        "【第4页】\n\n我逃出来了。\n但'它'跟着我。\n'它'在每一个影子里面。"
    };
    b19.totalPages = b19.pages.size();
    b19.isRead = false;
    b19.isSpecial = true;
    books.push_back(b19);

    // 书籍20：最后警告
    Book b20;
    b20.title = "最后的警告";
    b20.author = "回声计划·内部";
    b20.symbol = 'K';
    b20.x = 16; b20.y = 13;
    b20.category = "警告";
    b20.pages = {
        "【警告 #001】\n\n'它'正在扩张。\n地下设施已经不够了。",
        "【警告 #002】\n\n'它'正在通过声波传播。\n每一个听到声音的人，\n都会成为'它'的一部分。",
        "【警告 #003】\n\n不要听。不要看。\n不要想。\n\n因为'它'已经在想了。",
        "【最后一行】\n\n7319是钥匙。\n也是牢笼。"
    };
    b20.totalPages = b20.pages.size();
    b20.isRead = false;
    b20.isSpecial = true;
    books.push_back(b20);

    // 在地图上放置书籍（如果目标位置被书架包围，则寻找附近可达位置）
    for (auto& book : books) {
        if (!(book.x < MAP_W && book.y < MAP_H)) continue;

        // 如果目标位置被书架占据或周围没有通路，尝试在邻近位置寻找可放置的空位
        bool needRelocate = false;
        if (map[book.y][book.x] == '#') needRelocate = true;
        else {
            // 检查4邻域是否有非书架的可通行格
            bool hasOpenNeighbor = false;
            const int dxs[4] = {1,-1,0,0};
            const int dys[4] = {0,0,1,-1};
            for (int d = 0; d < 4; ++d) {
                int nx = book.x + dxs[d];
                int ny = book.y + dys[d];
                if (nx >= 1 && nx < MAP_W-1 && ny >= 1 && ny < MAP_H-1) {
                    if (map[ny][nx] != '#') { hasOpenNeighbor = true; break; }
                }
            }
            if (!hasOpenNeighbor) needRelocate = true;
        }

        if (needRelocate) {
            bool placed = false;
            // 在半径内线性搜索可放置位置（优先靠近原点）
            for (int r = 1; r <= 6 && !placed; ++r) {
                for (int dy = -r; dy <= r && !placed; ++dy) {
                    for (int dx = -r; dx <= r; ++dx) {
                        int nx = book.x + dx;
                        int ny = book.y + dy;
                        if (nx >= 1 && nx < MAP_W-1 && ny >= 1 && ny < MAP_H-1) {
                            if (map[ny][nx] != '#') {
                                book.x = nx;
                                book.y = ny;
                                placed = true;
                                break;
                            }
                        }
                    }
                }
            }
            if (!placed) {
                // 找不到合适位置，跳过放置该书
                continue;
            }
        }

        map[book.y][book.x] = book.symbol;
    }

    // 玩家初始位置
    int px = 2, py = MAP_H / 2;
    bool inLibrary = true;
    bool isEscaping = false;
    int booksRead = 0;
    int depthLevel = 0;
    int gazeTriggered = false;

    // 实体
    vector<Gazer> gazers;

    // 眼睛jumpscare标志（只在最后触发一次）
    bool finalJumpScare = false;
    bool jumpScareDone = false;

    // 阅读状态
    bool isReading = false;
    int readingBookIndex = -1;
    int readingPage = 0;

    // 最后一次眼睛闪现的计时器
    int eyeFlashTimer = 0;

    // ---------- 主循环 ----------
    while (inLibrary) {
        clearScreen();

        // ---------- 阅读模式 ----------
        if (isReading && readingBookIndex >= 0 && readingBookIndex < books.size()) {
            Book& currentBook = books[readingBookIndex];

            setColor(14);
            cout << "╔═══════════════════════════════════════════════════════════════╗" << endl;
            cout << "║  《" << setw(40) << left << currentBook.title.substr(0, 40) << "》  ║" << endl;
            cout << "║  作者：" << setw(35) << left << currentBook.author.substr(0, 35) 
                 << "  [" << currentBook.category << "]" << "║" << endl;
            cout << "╠═══════════════════════════════════════════════════════════════╣" << endl;
            setColor(7);

            if (readingPage >= 0 && readingPage < currentBook.pages.size()) {
                string content = currentBook.pages[readingPage];
                vector<string> lines;
                string line;
                for (char c : content) {
                    if (c == '\n') {
                        lines.push_back(line);
                        line.clear();
                    } else {
                        line += c;
                    }
                }
                if (!line.empty()) lines.push_back(line);

                for (const string& l : lines) {
                    cout << "║  " << setw(55) << left << l.substr(0, 55) << "║" << endl;
                }
            }

            cout << "╠═══════════════════════════════════════════════════════════════╣" << endl;
            cout << "║  第 " << (readingPage + 1) << "/" << currentBook.totalPages << " 页";
            cout << setw(40) << " " << "║" << endl;
            cout << "╚═══════════════════════════════════════════════════════════════╝" << endl;

            setColor(7);
            cout << "\n  [k← →l] 翻页  [Space] 合上书  [E] 标记为已读" << endl;

            char key = _getch();
            if (key == 27) {
                isReading = false;
                continue;
            } else if (key == 'k' || key == 'K') {
                if (readingPage > 0) readingPage--;
            } else if (key == 'l' || key == 'L') {
                if (readingPage < currentBook.totalPages - 1) readingPage++;
            } else if (key == ' ') {
                isReading = false;
                if (!currentBook.isRead) {
                    currentBook.isRead = true;
                    booksRead++;
                    if (currentBook.isSpecial) {
                        setColor(13);
                        typewriter("\n[你感到书中有些东西进入了你的意识...]", 15);
                        resetColor();
                        delay(500);
                    }
                }
            } else if (key == 'e' || key == 'E') {
                if (!currentBook.isRead) {
                    currentBook.isRead = true;
                    booksRead++;
                    setColor(10);
                    typewriter("\n[已标记为已读]", 15);
                    resetColor();
                    delay(300);
                }
                isReading = false;
            }
            continue;
        }

        // ---------- 正常游戏模式 ----------
        setColor(14);
        cout << "╔═══════════════════════════════════════════════════════════════╗" << endl;
        cout << "║                   图 书 馆                                  ║" << endl;
        cout << "╠═══════════════════════════════════════════════════════════════╣" << endl;
        setColor(7);
        cout << "║  已读: " << booksRead << "/" << books.size() << " 本";
        cout << "  深度: " << depthLevel << "/10";
        cout << setw(25) << " " << "║" << endl;

        bool hasActiveGazer = false;
        for (const auto& g : gazers) {
            if (g.isActive) { hasActiveGazer = true; break; }
        }
        if (hasActiveGazer) {
            setColor(12);
            cout << "║   你感到有视线落在你身上...";
            cout << setw(26) << " " << "║" << endl;
            resetColor();
        }
        cout << "╚═══════════════════════════════════════════════════════════════╝" << endl;

        // 渲染地图
        cout << "   ";
        for (int j = 0; j < MAP_W; j += 2) {
            cout << (j / 2) % 10;
        }
        cout << endl;

        for (int i = 0; i < MAP_H; ++i) {
            cout << setw(2) << i % 10 << " ";
            for (int j = 0; j < MAP_W; ++j) {
                bool rendered = false;

                if (i == py && j == px) {
                    setColor(10);
                    cout << 'H';
                    resetColor();
                    continue;
                }

                for (const auto& g : gazers) {
                    if (g.isActive && g.x == j && g.y == i) {
                        setColor(12);
                        cout << g.symbol;
                        resetColor();
                        rendered = true;
                        break;
                    }
                }
                if (rendered) continue;

                for (const auto& book : books) {
                    if (book.x == j && book.y == i) {
                        if (book.isRead) {
                            setColor(8);
                            cout << '.';
                            resetColor();
                        } else {
                            setColor(14);
                            cout << book.symbol;
                            resetColor();
                        }
                        rendered = true;
                        break;
                    }
                }
                if (rendered) continue;

                char cell = map[i][j];
                if (cell == '#') {
                    setColor(8);
                    cout << '#';
                    resetColor();
                } else {
                    cout << cell;
                }
            }
            cout << endl;
        }

        setColor(7);
        cout << "\n  [WASD] 移动  [E] 阅读书籍  [Q] 状态" << endl;

        if (depthLevel < 3) {
            cout << "  [入口区域：书架整齐排列]" << endl;
        } else if (depthLevel < 5) {
            cout << "  [书架开始变得杂乱无章...]" << endl;
        } else if (depthLevel < 7) {
            cout << "  [这里很安静... 太安静了...]" << endl;
        } else if (depthLevel < 9) {
            cout << "  [你感觉到某种存在正在注视着你...]" << endl;
        } else {
            setColor(12);
            cout << "  [你已经走得太深了... 墙壁在呼吸]" << endl;
            resetColor();
        }

        // ---------- 输入处理 ----------
        char key = _getch();
        int nx = px, ny = py;
        bool moved = false;

        if (key == 'w' || key == 'W') { ny--; moved = true; }
        else if (key == 's' || key == 'S') { ny++; moved = true; }
        else if (key == 'a' || key == 'A') { nx--; moved = true; }
        else if (key == 'd' || key == 'D') { nx++; moved = true; }
        else if (key == 'e' || key == 'E') {
            bool found = false;
            for (int i = 0; i < books.size(); ++i) {
                if (abs(books[i].x - px) <= 1 && abs(books[i].y - py) <= 1) {
                    if (!books[i].isRead) {
                        isReading = true;
                        readingBookIndex = i;
                        readingPage = 0;
                        found = true;
                        break;
                    } else {
                        setColor(8);
                        typewriter("\n[这本书你已经读过了]", 15);
                        resetColor();
                        delay(300);
                        found = true;
                        break;
                    }
                }
            }
            if (!found) {
                setColor(8);
                cout << "\n[这里没有可读的书]";
                resetColor();
                delay(300);
            }
            continue;
        } else if (key == 'q' || key == 'Q') {
            clearScreen();
            setColor(11);
            cout << "╔══════════════════════════════════════════╗" << endl;
            cout << "║           图 书 馆 状 态               ║" << endl;
            cout << "╠══════════════════════════════════════════╣" << endl;
            setColor(7);
            cout << "║  已读书籍: " << booksRead << "/" << books.size() << string(20, ' ') << "║" << endl;
            cout << "║  深入程度: " << depthLevel << "/10" << string(22, ' ') << "║" << endl;
            cout << "║  位置: (" << px << "," << py << ")" << string(24, ' ') << "║" << endl;
            cout << "║  实体: " << (hasActiveGazer ? "存在" : "无") << string(27, ' ') << "║" << endl;
            cout << "╚══════════════════════════════════════════╝" << endl;
            resetColor();
            waitAnyKey();
            continue;
        }

        if (moved) {
            if (nx > 0 && nx < MAP_W - 1 && ny > 0 && ny < MAP_H - 1) {
                if (map[ny][nx] != '#') {
                    px = nx;
                    py = ny;
                }
            }
        }

        // 更新深度
        int newDepth = min(10, (px * 2 + py) / 10);
        if (newDepth > depthLevel) {
            depthLevel = newDepth;

            if (depthLevel >= 5 && !gazeTriggered) {
                int spawnCount = 2 + (depthLevel - 5) / 2;
                vector<pair<int, int>> spawnPositions;
                for (int i = 0; i < spawnCount * 8; ++i) {
                    int sx = px + (rand() % 20 - 10);
                    int sy = py + (rand() % 20 - 10);
                    if (sx > 1 && sx < MAP_W - 1 && sy > 1 && sy < MAP_H - 1) {
                        if (map[sy][sx] == ' ') {
                            spawnPositions.push_back({sx, sy});
                        }
                    }
                }
                shuffle(spawnPositions.begin(), spawnPositions.end(), gen);
                int actualSpawn = min(spawnCount, (int)spawnPositions.size());
                for (int i = 0; i < actualSpawn; ++i) {
                    auto& pos = spawnPositions[i];
                    Gazer g;
                    g.x = pos.first;
                    g.y = pos.second;
                    g.symbol = 'G';
                    g.isActive = true;
                    g.gazeAngle = 1;
                    g.isStaring = false;
                    g.gazeTimer = 0;
                    gazers.push_back(g);
                    map[pos.second][pos.first] = 'G';
                }
                gazeTriggered = true;

                setColor(12);
                typewriter("\n[警告] 你感到有什么东西在看着你...", 20);
                resetColor();
                waitAnyKey();
            }
        }

        // 凝视者AI
        for (auto& g : gazers) {
            if (!g.isActive) continue;
            int dist = abs(g.x - px) + abs(g.y - py);

            if (dist < 12) {
                g.isStaring = true;
                g.gazeTimer++;
                int dx = px - g.x;
                int dy = py - g.y;
                if (abs(dx) > abs(dy)) {
                    g.gazeAngle = (dx > 0) ? 2 : 0;
                } else {
                    g.gazeAngle = 1;
                }

                if (dist < 3 && g.gazeTimer > 40) {
                    setColor(12);
                    typewriter("\n[你与'它'对视了... 你的意识开始扭曲]", 15);
                    resetColor();
                    delay(800);
                    isEscaping = true;
                    inLibrary = false;
                    break;
                }
            } else {
                g.isStaring = false;
                if (g.gazeTimer > 0) g.gazeTimer--;
            }
        }

        // 检查是否读完所有书
        if (booksRead >= books.size()) {
            setColor(14);
            typewriter("\n你读完了所有的书...", 15);
            typewriter("你拼凑出了完整的真相：", 15);
            typewriter("'回声计划'是一个与地下实体沟通的秘密项目。", 15);
            typewriter("'它'不是一种生物，而是一种集体意识。", 15);
            typewriter("7319 是通往真相的密码。", 15);
            resetColor();
            waitAnyKey();
            isEscaping = true;
            inLibrary = false;
            break;
        }

        // 随机氛围
        if (depthLevel >= 4 && rand() % 100 < 2) {
            setColor(8);
            cout << "\n  [远处传来翻书的声音...]";
            resetColor();
            delay(300);
        }
        if (depthLevel >= 6 && rand() % 100 < 2) {
            setColor(12);
            cout << "\n  [你感觉到有东西在触碰你的肩膀]";
            resetColor();
            delay(400);
        }

        if (isEscaping) break;
    }

    // ---------- 结局：最终眼睛jumpscare ----------
    clearScreen();
    
    // 先显示文字，然后突然出现眼睛
    setColor(12);
    typewriter("╔══════════════════════════════════════════╗", 10);
    typewriter("║                                        ║", 5);
    typewriter("║   你被传送出了图书馆...                 ║", 15);
    typewriter("║   但你知道，它已经看到你了。           ║", 15);
    typewriter("║                                        ║", 5);
    typewriter("║   你低头看着手心，上面写着：           ║", 15);
    typewriter("║                                        ║", 5);
    setColor(13);
    typewriter("║        '7319 是唯一的出路'              ║", 15);
    resetColor();
    typewriter("║                                        ║", 5);
    typewriter("╚══════════════════════════════════════════╝", 10);
    resetColor();
    
    delay(1500);
    
    // 清屏并显示最终jumpscare眼睛
    clearScreen();
    setColor(12);
    
    // ASCII画
    cout << endl << endl << endl;
    cout << R"(





                    ...:::--::...                                              ..:::-::::
               .--+===-:...::-=--:.                                          :--=--:...::=+=+=-:
             ..-=+*+-.         :=---:.                                    .---=:.         :+++=-:.
            -=+***+.             --===-.                                :-==--.             =***+=-:
           -++***+.    .=.:    .  -==---:.                            ::--==-.  .   : -:     =****+=.
          :==++++=                -----::..                           .:-----                :++++==-.
        .:-====+=-.               :----::.  .                     ....::-----                :=+====-::
        .:::--====:              .-----::....                   :. ...::-----:              .====---::.
         .::--=--==-.           :------:.                        .. ...::-----:.           :===-=--::..
           .::--=====-.      ..:----::...                              ..:::----:.      .-=====---:.
              ..::::::---:::-:::....                                        ...:::::::----:::-::..
                   .  . .. .                                                        .....  .)" << endl;
    resetColor();
    
    setColor(12);
    cout << endl << endl;
    typewriter("   [它一直在看着你]", 50);
    typewriter("   [你无处可逃]", 50);
    resetColor();
    
    delay(2000);
    clearScreen();


    gameState.hasFoundClue = true;
    gameState.glitchLevel = min(10, gameState.glitchLevel + 3);

    setColor(10);
    typewriter("\n[剧情更新] 图书馆的真相：");
    typewriter("- '回声计划'是连接地下实体'它'的秘密项目");
    typewriter("- '它'是一种集体意识，通过7.83Hz声波传播");
    typewriter("- 城市下方有一个完整的地下设施网络");
    typewriter("- 7319 是通往地下设施的核心密码");
    typewriter("- 你已经引起了'它'的注意...");
    resetColor();
    waitAnyKey();
}

// ============ 地图探索场景 ============
// ============ 城市地图系统（大型版） ============
struct Building {
    string name;
    char symbol;
    int x, y;
    int width, height;
    bool isExplored;
    string description;
    vector<string> events;
};

void cityMapScene() {
    clearScreen();
    setColor(10);
    typewriter("=== 城市探索 ===", 30);
    setColor(7);
    typewriter("\n你很不安，出门探索...");
    typewriter("探索各个建筑，寻找线索和真相。");
    typewriter("使用 WASD 移动，到达建筑附近按 E 进入。\n");

    // 大型地图尺寸
    const int MAP_WIDTH = 60;
    const int MAP_HEIGHT = 30;

    // 初始化地图（全部为空格）
    vector<vector<char>> map(MAP_HEIGHT, vector<char>(MAP_WIDTH, ' '));

    // 创建边界
    for (int i = 0; i < MAP_HEIGHT; ++i) {
        for (int j = 0; j < MAP_WIDTH; ++j) {
            if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
                map[i][j] = '#';
            }
        }
    }
    // 定义建筑物
    vector<Building> buildings = {
        {"学校", 'S', 5, 5, 8, 6, false, "你的学校，但里面空无一人",
         {"你走进学校，教室里桌椅凌乱", "黑板上写着'它来了'", "墙上贴着泛黄的寻人启事"}},

        {"邮局", 'P', 18, 4, 6, 5, false, "邮局大门敞开，信件散落一地",
         {"你发现了一封未寄出的信", "信上写着'真相在医院'", "落款日期是三天前"}},

        {"超市", 'M', 30, 8, 10, 6, false, "大型超市，货架上的商品散落一地",
         {"广播在循环播放紧急通知", "你找到了一些急救用品", "收银台似乎被人匆忙翻过"}},

        {"商场", 'C', 45, 12, 8, 7, false, "空荡荡的商场，只有应急灯在闪烁",
         {"所有显示屏都显示着扭曲的人形", "你感到有人在注视着你", "电梯间传来奇怪的声音"}},

        {"公园", 'P', 38, 22, 10, 5, false, "寂静的公园，连鸟叫声都没有",
         {"长椅上放着一本日记", "日记里提到'？？？？是密码'", "秋千在无人推动下摇晃"}},

        {"医院", 'H', 10, 20, 12, 8, false, "阴森的医院，大门半开",
         {"你听到楼上传来的脚步声", "空气中弥漫着消毒水味", "墙壁上似乎有抓痕"}},

        {"警局", 'A', 22, 18, 6, 5, false, "警察局的大门虚掩着",
         {"办公桌上散落着文件", "其中一个文件夹标着'回声计划'", "有些文件被烧毁了"}},

        {"银行", 'B', 40, 3, 6, 5, false, "银行大门紧闭，但侧门开着",
         {"你发现了一份机密文件", "文件提到'实体入侵'", "金库门缝透出微光"}},

        {"图书馆", 'L', 50, 20, 8, 6, false, "图书馆里异常安静",
        {"你推开了图书馆的门...", "这里有无数的书", "但有什么东西在暗处注视着你"}},

        {"加油站", 'G', 28, 25, 6, 4, false, "加油站空无一人",
         {"广播在重复播放警告", "你看到远处似乎有什么东西在移动", "空气中弥漫着汽油味"}}
    };

    // 在地图上放置建筑物
    for (const auto& building : buildings) {
        for (int i = building.y; i < building.y + building.height && i < MAP_HEIGHT - 1; ++i) {
            for (int j = building.x; j < building.x + building.width && j < MAP_WIDTH - 1; ++j) {
                if (i == building.y || i == building.y + building.height - 1 ||
                    j == building.x || j == building.x + building.width - 1) {
                    map[i][j] = '#';
                }
                else {
                    map[i][j] = ' ';
                }
            }
        }
        // 标记建筑物入口（底部中间）
        int entranceX = building.x + building.width / 2;
        int entranceY = building.y + building.height;
        if (entranceX < MAP_WIDTH - 1 && entranceY < MAP_HEIGHT - 1) {
            map[entranceY][entranceX] = building.symbol;
        }
    }

    // 添加一些道路标记
    for (int i = 1; i < MAP_HEIGHT - 1; ++i) {
        for (int j = 1; j < MAP_WIDTH - 1; ++j) {
            if (map[i][j] == ' ') {
                // 随机添加一些路径
                if ((i + j) % 5 == 0 && rand() % 100 < 20) {
                    map[i][j] = '.';
                }
            }
        }
    }

    // 玩家初始位置
    int px = 1, py = 1;
    bool exploring = true;
    vector<string> visitedBuildings;
    Building* currentBuilding = nullptr;

    while (exploring) {
        clearScreen();
        setColor(14);
        cout << "=== 城市地图（探索模式） ===\n";
        setColor(7);

        // 渲染地图（缩小版）
        cout << "   ";
        for (int j = 0; j < MAP_WIDTH; j += 2) {
            cout << (j / 2) % 10;
        }
        cout << endl;

        for (int i = 0; i < MAP_HEIGHT; ++i) {
            cout << setw(2) << i % 10 << " ";
            for (int j = 0; j < MAP_WIDTH; ++j) {
                if (i == py && j == px) {
                    setColor(12);
                    cout << 'H'; // 玩家
                    resetColor();
                }
                else {
                    char cell = map[i][j];
                    if (cell == '#') {
                        setColor(8);
                        cout << cell;
                        resetColor();
                    }
                    else if (cell == '.') {
                        setColor(7);
                        cout << cell;
                    }
                    else if (cell != ' ') {
                        // 建筑标记
                        bool isBuilding = false;
                        for (const auto& building : buildings) {
                            if (building.symbol == cell) {
                                isBuilding = true;
                                setColor(11);
                                cout << cell;
                                resetColor();
                                break;
                            }
                        }
                        if (!isBuilding) {
                            cout << cell;
                        }
                    }
                    else {
                        cout << cell;
                    }
                }
            }
            cout << endl;
        }

        // 显示状态信息
        cout << "\n位置: (" << px << ", " << py << ") ";
        bool nearBuilding = false;
        string buildingName = "";

        for (const auto& building : buildings) {
            // 检查是否在建筑物附近（门口位置）
            int entranceX = building.x + building.width / 2;
            int entranceY = building.y + building.height;
            if (abs(px - entranceX) <= 1 && abs(py - entranceY) <= 1) {
                nearBuilding = true;
                buildingName = building.name;
                break;
            }
        }

        if (nearBuilding) {
            setColor(14);
            cout << " - 在" << buildingName << "附近 [E]进入";
            resetColor();
        }

        cout << "\n已探索: ";
        for (const auto& v : visitedBuildings) {
            cout << v << " ";
        }
        cout << "\n\n[WASD]移动 [E]进入建筑 [Q]退出\n";

        char c = _getch();
        int nx = px, ny = py;

        if (c == 'w' || c == 'W') ny--;
        else if (c == 's' || c == 'S') ny++;
        else if (c == 'a' || c == 'A') nx--;
        else if (c == 'd' || c == 'D') nx++;
        else if (c == 'e' || c == 'E') {
            // 尝试进入建筑
            for (auto& building : buildings) {
                int entranceX = building.x + building.width / 2;
                int entranceY = building.y + building.height;
                if (abs(px - entranceX) <= 1 && abs(py - entranceY) <= 1) {
                    currentBuilding = &building;
                    break;
                }
            }

            if (currentBuilding) {
                // 进入建筑内部
                clearScreen();
                setColor(14);
                cout << "=== " << currentBuilding->name << " ===" << endl;
                setColor(7);

                if (find(visitedBuildings.begin(), visitedBuildings.end(),
                    currentBuilding->name) == visitedBuildings.end()) {
                    visitedBuildings.push_back(currentBuilding->name);

                    for (const auto& event : currentBuilding->events) {
                        setColor(11);
                        typewriter(event, 20);
                        resetColor();
                        delay(200);
                    }
                }
                else {
                    setColor(8);
                    typewriter("你已经探索过这个地方了...", 15);
                    resetColor();
                }
                
                // 特殊事件
                if (currentBuilding->name == "医院") {
                    setColor(12);
                    typewriter("\n[警告] 你听到楼上传来了奇怪的声音...");
                    resetColor();
                    typewriter("你决定深入调查...");
                    waitAnyKey();
                    // 触发医院追逐战
                    exploring = false;
                    break;
                }

                if (currentBuilding->name == "图书馆") {
                    setColor(13);
                    typewriter("\n你找到了一本关于'回音计划'的书");
                    typewriter("书中提到：'实体通过高频声波入侵现实'");
                    resetColor();
                }
                if (currentBuilding->name == "邮局") {
                    // 进入邮局内部场景
                    setColor(12);
                    typewriter("\n[警告] 你感到邮局内部有异常能量波动...");
                    resetColor();
                    typewriter("你决定进入调查。");
                    waitAnyKey();

                    // 调用邮局场景
                    postOfficeScene();

                    // 从邮局出来后，标记为已探索
                    if (find(visitedBuildings.begin(), visitedBuildings.end(),
                        "邮局") == visitedBuildings.end()) {
                        visitedBuildings.push_back("邮局");
                    }

                    // 显示特殊状态
                    setColor(14);
                    typewriter("\n你从邮局出来了，手里紧紧攥着一张纸条...");
                    typewriter("纸条上写着：'7319 是钥匙'");
                    resetColor();
                    waitAnyKey();
                    currentBuilding = nullptr;
                    continue;
                }
                if (currentBuilding->name == "图书馆") {
                    libraryScene();
                    // 从图书馆出来后
                    if (find(visitedBuildings.begin(), visitedBuildings.end(), "图书馆") == visitedBuildings.end()) {
                        visitedBuildings.push_back("图书馆");
                    }
                    currentBuilding = nullptr;
                    continue;
                }
                currentBuilding = nullptr;
                waitAnyKey();
            }
            else {
                setColor(12);
                cout << "没有可以进入的建筑..." << endl;
                resetColor();
                delay(500);
            }
            continue;
        }
        else if (c == 'q' || c == 'Q') {
            exploring = false;
            break;
        }

        // 边界和碰撞检测
        if (nx > 0 && nx < MAP_WIDTH - 1 && ny > 0 && ny < MAP_HEIGHT - 1 &&
            map[ny][nx] != '#') {
            px = nx;
            py = ny;
        }

        // 随机
        if (rand() % 100 < 3) {
            clearScreen();
            setColor(12);
            typewriter("   [你听到远处传来低语...]", 15);
            resetColor();
            delay(300);
        }

        // 检查是否到达医院门口（特殊触发）
        for (const auto& building : buildings) {
            if (building.name == "医院") {
                int entranceX = building.x + building.width / 2;
                int entranceY = building.y + building.height;
                if (px == entranceX && py == entranceY) {
                    if (find(visitedBuildings.begin(), visitedBuildings.end(),
                        "医院") == visitedBuildings.end()) {
                        setColor(12);
                        typewriter("\n[自动进入] 医院的门突然打开了...", 20);
                        resetColor();
                        delay(500);
                        // 强制进入医院
                        exploring = false;
                        break;
                    }
                }
            }
        }
    }

    // 如果触发了医院场景，进入追逐战
    if (!exploring) {
        hospitalChaseWithAreas();
    }
}


// 补充，游戏开场
// ============ 序章场景 ============
struct DeskItem {
    string name;
    string description;
    char symbol;
    int x, y;
    bool isInteractable;
    bool hasBeenInteracted;
    function<void()> onInteract;
};

struct NPCDialog {
    string name;
    string text;
    int x, y;
    bool isActive;
    bool hasSpoken;
};

void prologueScene() {
    clearScreen();
    setColor(11);
    typewriter("=== 序章 ===", 30);
    setColor(7);
    typewriter("\n你缓缓醒来，头有点痛...");
    typewriter("你发现自己趴在教室的桌子上。");
    typewriter("窗外一片漆黑，教室里只有你一个人。\n");
    waitAnyKey();

    const int MAP_W = 30;
    const int MAP_H = 15;

    // 初始化地图
    vector<vector<char>> map(MAP_H, vector<char>(MAP_W, ' '));

    // 边界
    for (int i = 0; i < MAP_H; ++i) {
        for (int j = 0; j < MAP_W; ++j) {
            if (i == 0 || i == MAP_H - 1 || j == 0 || j == MAP_W - 1) {
                map[i][j] = '#';
            }
        }
    }

    // 教室内部布局
    // 讲台
    for (int i = 1; i <= 3; ++i) {
        for (int j = 12; j <= 17; ++j) {
            map[i][j] = '#';
        }
    }
    map[2][14] = ' '; // 讲台中间有个空格

    // 窗户（在左侧墙上）
    for (int i = 3; i <= 5; ++i) {
        map[i][0] = '=';
    }
    for (int i = 7; i <= 9; ++i) {
        map[i][0] = '=';
    }

    // 后门（右侧墙）
    map[7][MAP_W - 1] = 'D';
    map[8][MAP_W - 1] = 'D';

    // 桌子（3排）
    int desks[][2] = {
        {5, 5}, {10, 5}, {15, 5}, {20, 5},
        {5, 8}, {10, 8}, {15, 8}, {20, 8},
        {5, 11}, {10, 11}, {15, 11}, {20, 11}
    };

    for (auto& d : desks) {
        if (d[0] >= 0 && d[0] < MAP_W && d[1] >= 0 && d[1] < MAP_H) {
            map[d[1]][d[0]] = '=';
            if (d[0] + 1 < MAP_W) map[d[1]][d[0] + 1] = '=';
        }
    }

    // 可交互物品
    vector<DeskItem> items = {
        {"课桌", "一张普通的课桌，上面刻着一些字", '=', 5, 5, true, false, nullptr},
        {"课桌", "课桌上放着一支笔和一本空白的笔记本", '=', 10, 5, true, false, nullptr},
        {"课桌", "课桌的抽屉里似乎有什么东西", '=', 15, 5, true, false, nullptr},
        {"课桌", "一张空课桌，上面有干涸的水渍", '=', 20, 5, true, false, nullptr},
        {"书包", "一个黑色书包，拉链半开着", 'B', 6, 8, true, false, nullptr},
        {"水杯", "一个不锈钢水杯，里面的水已经凉了", 'C', 11, 8, true, false, nullptr},
        {"手机", "一部手机，屏幕亮着，显示着一条消息", 'P', 16, 8, true, false, nullptr},
        {"书本", "一本《高等数学》，书页被翻到中间", 'B', 21, 8, true, false, nullptr},
        {"纸条", "一张揉皱的纸条，被丢在地上", 'N', 7, 11, true, false, nullptr},
        {"时钟", "墙上的挂钟，秒针在不断地颤抖", 'T', 3, 1, true, false, nullptr},
        {"黑板", "黑板上写着“我知道你在哪里”", 'W', 14, 1, true, false, nullptr},
        {"门", "教室的后门，似乎可以出去", 'D', MAP_W - 1, 8, true, false, nullptr}
    };

    // 给物品绑定交互函数
    int itemIndex = 0;
    for (auto& item : items) {
        item.onInteract = [&item, &items, itemIndex]() {
            clearScreen();
            setColor(11);
            cout << "=== " << item.name << " ===" << endl;
            setColor(7);

            if (item.hasBeenInteracted) {
                typewriter("你已经检查过这个了。", 15);
                waitAnyKey();
                return;
            }

            item.hasBeenInteracted = true;
            typewriter(item.description, 20);

            // 特殊物品的额外交互
            if (item.name == "手机") {
                setColor(14);
                typewriter("\n[消息内容]");
                typewriter("'你在哪里?'", 15);
                typewriter("'——王老师'", 15);
                setColor(12);
                typewriter("\n[发送时间] 23:47", 10);
                resetColor();
            }
            else if (item.name == "纸条") {
                setColor(14);
                typewriter("\n纸条上写着：");
                typewriter("'这是失去的世界'", 25);
                typewriter("'它来了。'", 25);
                resetColor();
            }
            else if (item.name == "时钟") {
                setColor(12);
                typewriter("\n[你注意到时钟的秒针在不停地颤抖...]");
                typewriter("[分针指向了 12，但时针指向了 6]");
                typewriter("[时间似乎在倒流...]");
                resetColor();
                // 触发一次轻微崩坏
                setColor(8);
                cout << "\n[系统异常] ";
                resetColor();
                cout << "你听到了远处的钟声...\n";
            }
            else if (item.name == "黑板") {
                setColor(8);
                typewriter("\n黑板上写着：");
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                typewriter("'我知道你在哪里'", 15);
                resetColor();
            }
            else if (item.name == "课桌" && item.x == 15 && item.y == 5) {
                setColor(14);
                typewriter("\n你发现了一本日记！");
                typewriter("[日记片段]");
                typewriter("'10月28日'");
				typewriter("'你们都在哪里?????'");
                typewriter("'?????????????????'");
                resetColor();
                // 获得线索
                gameState.hasFoundClue = true;
                setColor(10);
                cout << "\n[线索已记录] '消失的问卷'";
                resetColor();
            }
            else if (item.name == "门") {
                setColor(12);
                typewriter("\n你尝试推门...");
                delay(500);
                typewriter("门是锁着的。");
                typewriter("你听到门外有脚步声经过，但又停下了。");
                typewriter("你打开手机，想看看有没有网");
                resetColor();

                // 触发问卷引导
                setColor(14);
				typewriter("\n打开手机，不是熟悉的主页");
				typewriter("而是一个问卷调查页面，标题是：");
                resetColor();
                waitAnyKey();
                // 设置标志，强制进入问卷
                return;
            }

            waitAnyKey();
            };
        itemIndex++;
    }

    // 玩家初始位置
    int px = 14, py = 4;
    bool inPrologue = true;
    bool forceQuestionnaire = false;
    int interactionCount = 0;

    // 异常计数器 - 随着探索逐渐增加
    int anomalyLevel = 0;

    while (inPrologue && !forceQuestionnaire) {
        clearScreen();

        // 顶部标题（带状态）
        setColor(14);
        cout << "=== 深夜教室 (序章) ===";
        if (anomalyLevel > 3) {
            setColor(12);
            cout << "  你感觉有些不舒服...";
        }
        cout << endl;
        setColor(7);

        // 渲染地图
        cout << "   ";
        for (int j = 0; j < MAP_W; j += 2) {
            cout << (j / 2) % 10;
        }
        cout << endl;

        for (int i = 0; i < MAP_H; ++i) {
            cout << setw(2) << i % 10 << " ";
            for (int j = 0; j < MAP_W; ++j) {
                bool isItem = false;
                bool isPlayer = (i == py && j == px);

                if (isPlayer) {
                    setColor(10);
                    cout << '@';
                    resetColor();
                    continue;
                }

                // 检查是否有物品在这个位置
                for (const auto& item : items) {
                    if (item.x == j && item.y == i) {
                        isItem = true;
                        if (item.hasBeenInteracted) {
                            setColor(8);
                            cout << '.';
                            resetColor();
                        }
                        else {
                            setColor(14);
                            cout << item.symbol;
                            resetColor();
                        }
                        break;
                    }
                }

                if (!isItem) {
                    char cell = map[i][j];
                    if (cell == '#') {
                        setColor(8);
                        cout << '#';
                        resetColor();
                    }
                    else if (cell == '=') {
                        cout << '=';
                    }
                    else if (cell == 'D') {
                        setColor(11);
                        cout << 'D';
                        resetColor();
                    }
                    else if (cell == '=') {
                        cout << '=';
                    }
                    else {
                        cout << cell;
                    }
                }
            }
            cout << endl;
        }

        // 交互提示
        cout << "\n位置: (" << px << ", " << py << ") ";
        bool nearItem = false;
        string itemName = "";

        for (const auto& item : items) {
            if (abs(item.x - px) <= 1 && abs(item.y - py) <= 1) {
                nearItem = true;
                itemName = item.name;
                break;
            }
        }

        if (nearItem) {
            setColor(14);
            cout << "[E] 检查 " << itemName;
            resetColor();
        }

        cout << "  探索: " << interactionCount << "/12";
        cout << "\n[WASD]移动 [E]交互 [Q]坐在座位上等待\n";

        // 异常现象
        if (anomalyLevel > 0 && rand() % 100 < anomalyLevel * 2) {
            setColor(12);
            cout << "\n[你感觉有人在看着你...]";
            resetColor();
        }

        char c = _getch();
        int nx = px, ny = py;

        if (c == 'w' || c == 'W') ny--;
        else if (c == 's' || c == 'S') ny++;
        else if (c == 'a' || c == 'A') nx--;
        else if (c == 'd' || c == 'D') nx++;
        else if (c == 'e' || c == 'E') {
            // 交互
            bool interacted = false;
            for (auto& item : items) {
                if (abs(item.x - px) <= 1 && abs(item.y - py) <= 1 && item.isInteractable) {
                    item.onInteract();
                    interactionCount++;
                    interacted = true;

                    // 检查是否触发了强制问卷（门）
                    if (item.name == "门") {
                        forceQuestionnaire = true;
                    }

                    // 每次交互增加异常度
                    anomalyLevel = min(10, anomalyLevel + 1);
                    break;
                }
            }
            if (!interacted) {
                setColor(8);
                cout << "\n这里没有什么可检查的。";
                resetColor();
                delay(300);
            }
            continue;
        }
        else if (c == 'q' || c == 'Q') {
            // 坐在座位上
            if (abs(px - 14) <= 2 && abs(py - 4) <= 1) {
                setColor(11);
                typewriter("\n你坐在座位上，闭上眼睛...");
                typewriter("你感到一阵困意...");
                resetColor();
                delay(500);

                setColor(12);
                typewriter("\n[一阵强光闪过]");
                typewriter("[你听到了广播声]");
                resetColor();
                delay(300);

                setColor(14);
                typewriter("\n'请全体学生到报告厅集合，进行年度问卷评估'");
                typewriter("'重复，请全体学生到报告厅集合...'");
                resetColor();
                delay(300);

                setColor(8);
                typewriter("可这里空无一人");
                resetColor();
                waitAnyKey();
                forceQuestionnaire = true;
            }
            else {
                setColor(8);
                cout << "\n你坐在了地上，感觉一阵诡异";
                resetColor();
                delay(300);
            }
            continue;
        }

        // 移动碰撞检测
        if (nx > 0 && nx < MAP_W - 1 && ny > 0 && ny < MAP_H - 1) {
            char target = map[ny][nx];
            if (target != '#') {
                px = nx;
                py = ny;

                // 走到某些位置触发特殊事件
                if (px == 3 && py == 4) {
                    setColor(8);
                    cout << "\n[你站在窗前，外面一片漆黑...]";
                    cout << "\n[窗户上倒映出你的脸，但似乎...不是你？]";
                    resetColor();
                    delay(300);
                    anomalyLevel = min(10, anomalyLevel + 2);
                }
            }
        }
    }

    // 序章结束，进入问卷
    clearScreen();
    setColor(12);
    typewriter("========================================", 20);
    typewriter("           问卷调查", 30);
    typewriter("========================================", 20);
    setColor(7);
    waitAnyKey();

    // 进入问卷场景
    questionnaireScene();
}

// ============ 主函数 ============
int main() {
    // cons编码（划掉）    会乱码！！！！！！！！！
    //system("chcp 65001 > nul");

	typewriter("为了你的体验，请将窗口最大化", 20);
	Sleep(1500);
	clearScreen();

    // 游戏流程

	prologueScene();          // 序章
    wechatScene();          // 交互 (做了不少啦)
    cityMapScene();             // 地图探索
    //libraryScene(); //debug
    
    if (gameState.hasEscaped) {
        // 最终结局...
        clearScreen();
        setColor(12);
        typewriter("========================================", 20);
        typewriter("         它 来 了", 30);
        typewriter("========================================", 20);
        typewriter("\n你看到了真相，但你也成为了真相的一部分。");
        typewriter("这座城市正在被入侵，没有人能逃脱。");
        typewriter("\n" + string(30, '='));
        typewriter("\n但一切都已经太迟了...");
        typewriter("\n\n你能做些什么?");
        typewriter("\n游戏结束。");
        resetColor();

        MessageBox(NULL, L"感谢游玩\n\n你未被吞没",
            L"结局", MB_ICONINFORMATION | MB_OK);
    }
    else { //你别问我这个检测机制怎么这么烂，因为还没做完
        clearScreen();
        setColor(12);
        typewriter("=== 你未能逃脱 ===", 25);
        typewriter("实体吞噬了你的意识...");
        typewriter("游戏结束。");
        resetColor();
    }

    return 0;
}