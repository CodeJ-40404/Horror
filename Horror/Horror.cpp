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
    file2 << "1. 医院的房间号是3位数\n";
    file2 << "2. 记得带伞，外面在下雨\n";
    file2 << "3. 最后一道题的答案是7\n";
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
    setColor(11);
    typewriter("=== 微信界面 ===", 30);
    setColor(7);
    typewriter("\n你感到一阵诡异，想问问老师发生了什么。");
    typewriter("点击屏幕上的联系人发送消息...\n");

    // 模拟微信联系人
    vector<string> contacts = { "张老师", "李老师", "王老师", "辅导员", "班长" };
    map<string, vector<WeChatMessage>> chatHistory;

    for (const auto& contact : contacts) {
        chatHistory[contact] = {
            {"系统", "你好，发生了什么？", false},
            {contact, "...", true}
        };
    }

    // 交互模拟
    int choice;
    while (true) {
        clearScreen();
        setColor(14);
        cout << "=== 微信联系人 ===\n";
        setColor(7);
        for (int i = 0; i < contacts.size(); ++i) {
            cout << i + 1 << ". " << contacts[i] << endl;
        }
        cout << "0. 退出\n选择联系人: ";

        cin >> choice;
        if (choice == 0) break;
        if (choice < 1 || choice > contacts.size()) continue;

        string contact = contacts[choice - 1];
        clearScreen();
        setColor(14);
        cout << "=== 与 " << contact << " 的聊天 ===\n";
        setColor(7);

        // 显示聊天记录
        for (const auto& msg : chatHistory[contact]) {
            if (msg.isSelf) {
                setColor(10);
                cout << "[你] ";
            }
            else {
                setColor(11);
                cout << "[" << msg.sender << "] ";
            }
            resetColor();
            typewriter(msg.content, 20);
            delay(100);
        }

        // 自动发送消息动画
        setColor(10);
        typewriter("[你] 老师，为什么刚才的问卷会这样？", 15);
        resetColor();
        delay(500);

        // 乱码回复
        setColor(12);
        string reply;
        for (int i = 0; i < 30; ++i) {
            reply += randomChar();
        }
        typewriter("[" + contact + "] " + reply, 10);
        resetColor();
        delay(500);

        // 更多乱码
        for (int i = 0; i < 3; ++i) {
            string more;
            for (int j = 0; j < 20; ++j) {
                more += randomChar();
            }
            setColor(12);
            typewriter("[" + contact + "] " + more, 8);
            resetColor();
            delay(300);
        }

        typewriter("\n无人回应，只有乱码...");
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
    typewriter("\n你来到了一个陌生的城市...");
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
        {"学校", 'S', 5, 5, 8, 6, false, "一所看似普通的学校，但里面空无一人",
         {"你走进学校，教室里桌椅凌乱", "黑板上写着'它来了'", "墙上贴着泛黄的寻人启事"}},

        {"邮局", 'P', 18, 4, 6, 5, false, "邮局大门敞开，信件散落一地",
         {"你发现了一封未寄出的信", "信上写着'真相在医院'", "落款日期是三天前"}},

        {"超市", 'M', 30, 8, 10, 6, false, "大型超市，货架上的商品散落一地",
         {"广播在循环播放紧急通知", "你找到了一些急救用品", "收银台似乎被人匆忙翻过"}},

        {"商场", 'C', 45, 12, 8, 7, false, "空荡荡的商场，只有应急灯在闪烁",
         {"所有显示屏都显示着扭曲的人形", "你感到有人在注视着你", "电梯间传来奇怪的声音"}},

        {"公园", 'P', 38, 22, 10, 5, false, "寂静的公园，连鸟叫声都没有",
         {"长椅上放着一本日记", "日记里提到'7319是密码'", "秋千在无人推动下摇晃"}},

        {"医院", 'H', 10, 20, 12, 8, false, "阴森的医院，大门半开",
         {"你听到楼上传来的脚步声", "空气中弥漫着消毒水味", "墙壁上似乎有抓痕"}},

        {"警局", 'A', 22, 18, 6, 5, false, "警察局的大门虚掩着",
         {"办公桌上散落着文件", "其中一个文件夹标着'回声计划'", "有些文件被烧毁了"}},

        {"银行", 'B', 40, 3, 6, 5, false, "银行大门紧闭，但侧门开着",
         {"你发现了一份机密文件", "文件提到'实体入侵'", "金库门缝透出微光"}},

        {"图书馆", 'L', 50, 20, 8, 6, false, "图书馆里异常安静",
         {"你找到了关于'高频声波'的书", "书上写着'危险'", "书页间夹着一张地图"}},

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

        // 随机恐怖效果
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


// ============ 主函数 ============
int main() {
    createGameFiles();

    // 游戏流程


    questionnaireScene();    // 问卷崩坏
    wechatScene();          // 微信交互
    cityMapScene();             // 地图探索

    // 根据状态决定结局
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
        typewriter("\n记住：7319 是最后的密码。");
        typewriter("\n但一切都已经太迟了...");
        typewriter("\n\n[系统强制关闭]");
        typewriter("\n游戏结束。");
        resetColor();

        MessageBox(NULL, L"感谢游玩\n\n真相永远存在，只是你选择不看",
            L"回音计划 - 结局", MB_ICONINFORMATION | MB_OK);
    }
    else {
        clearScreen();
        setColor(12);
        typewriter("=== 你未能逃脱 ===", 25);
        typewriter("实体吞噬了你的意识...");
        typewriter("游戏结束。");
        resetColor();
    }

    return 0;
}