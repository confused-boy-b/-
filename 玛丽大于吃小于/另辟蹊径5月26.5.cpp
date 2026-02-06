//#define  _CRT_SECURE_NO_WARNINGS
//
//#include <iostream>
//#include <stdio.h>
//#include <easyx.h>
//#include <graphics.h>
//#include <conio.h>
//#include <windows.h>
//#include <time.h>
//#include <string>
//#include <cstring>
//#include <ctype.h>
//#include <cmath>
//#include <mmsystem.h>
//
//#pragma comment(lib, "winmm.lib") // 确保链接了 winmm.lib
//
//// 计算end到begin的时间，单位为秒，double类型，begin和end都是clock_t类型
//#define getTime(begin, end) ((double)(end - begin) / CLOCKS_PER_SEC)
//
//// 图形化界面的宽和高
//#define GRAPHWIDTH 1136
//#define GRAPHHEIGHT 640
//
//// NPC鱼的数量上限
//#define NPCSMAX 10
//
//// 玩家鱼的移动速度
//#define PLAYERSPEED 8
//// 玩家鱼的冲刺速度
//#define ENERGY_SPEED 12
//
//// 玩家鱼的体型上限
//#define PLAYERSIZEMAX 555
//
//// 无敌闪烁频率
//#define PROTECTEDINTERVAL 0.20
//// 无敌时间  扣血后无敌2秒
//#define PROTECTEDTIME 2.00
//
//// 限时模式规定的分数
//#define PROSCRIBEDSCORE 200
//// 限时模式规定的时间(单位：秒)
//#define PROSCRIBEDTIME 60.10
//
//// NPC鱼生成偏移量
//#define NPCGENERATEOFFENSE 250
//
//// 计算end到begin的时间，单位为秒，double类型，begin和end都是clock_t类型 用于无敌闪烁处理
//#define getTime(begin, end) ((double)(end - begin) / CLOCKS_PER_SEC)
//
//// -------------------------数据设计----------------------------------------(ceil)
//
///*
//NPC鱼的结构体
//*/
//typedef struct NPC {
//    int x;			    // NPC的x坐标
//    int y;			    // NPC的y坐标
//    double h;           // w由宽高比计算得来
//    int speed;		    // NPC鱼的移动速度
//
//    int dir;			//NPC鱼的朝向
//    bool isLife; 		//是否存活 false表示死亡 true表示存活如果NPC死亡 在下次生成NPC判断时重新为该NPC初始化
//} NPC;
//
///*
//玩家鱼的结构体
//*/
//typedef struct Player {
//    int x, y;					        // 玩家鱼的x, y坐标
//
//    int w = 177 / 2, h = 110 / 2;       // 玩家鱼的分辨率
//    double k;                           // 玩家鱼的体积系数
//
//    double speed;                       // 玩家的速度
//    int dir;                            // 玩家的方向
//
//    int hp;                             // 当前玩家鱼的生命值 (可以碰到等级高于自己鱼的次数)
//    int hpMax;                          // 玩家鱼的生命值上限
//    int energy;					        // 当前体力值
//    int energyMax;				        // 玩家鱼的体力值上限
//
//    int score;
//    bool _protected;			        // 是否处于无敌状态
//    clock_t _proBegin;                  // 开始无敌的时间
//    clock_t intervalBegin;
//    int interval;                       // 用来标记是否需要打印或不打印来实现闪烁效果
//
//    int index = 0;                      // 用于切换皮肤
//} Player;
//
///*
//关卡的结构体
//*/
//typedef struct {
//    // 记录游戏模式：0表示未设置  1表示限时模式  2表示无尽模式
//    int pattern;
//    // 记录游戏难度：0 1 2 分别对应 简单 普通 困难
//    int degree;
//    // 游戏剩余的时间
//    double lostTime;
//    // 开始游戏的时间
//    clock_t begin;
//    // 当前时间
//    clock_t now;
//}Game;
//
//Player player;          //玩家
//NPC npc[NPCSMAX];       //NPC
//Game game;              //游戏相关设置
//ExMessage msg = { 0 };	//定义消息结构体变量
//
//double npc_AR[5] = { 335 / 150 , 265 / 160 , 230 / 205 , 265 / 175 , 265 / 125 };		//存放NPC的AR 即宽高比
//
//bool musicSwitch;       //记录背景音乐开关状态
//int musicVolume;        //背景音乐的
//
//// -------------------------数据设计----------------------------------------(floor)
//
//
//// ---------------------------service-------------------------------------(ceil)
//
//bool drawbutton(int x, int y, int w, int h, const char* text);
//
//bool inArea(int mx, int my, int x, int y, int w, int h);
//
//void difficultySelectionView();
//
//bool checkCollision(int i);
//
///* 1.
//    负责人: 煊煊
//    功能: 程序启动时的加载
//        包括创建随机数种子, 初始化主题和难度等内容
//    参数: void
//    返回值: void
//*/
//void load();
//
//
///* 2.
//    负责人: 阿聪
//    功能: 初始化游戏数据
//        设置玩家鱼初始状态（等级、位置、生命、体力、方向等）
//        初始化关卡（分数、时间）
//        分配NPC鱼数组内存并初始化
//        加载主题和地图的图像资源
//    参数: void
//    返回值: void
//*/
//void init();
//
//
///* 3.
//    负责人: 小E
//    功能: 更新玩家鱼状态
//        根据键盘输入更新玩家鱼位置（普通移动或冲刺）
//        处理体力消耗与恢复
//        处理无敌状态计时
//    参数:
//        key: 键盘输入（例如'w'、'a'、's'、'd'、'space'）
//    返回值: void
//*/
//void updatePlayer();
//
//
///* 4.
//    负责人: 机构
//    功能: 生成NPC鱼
//        遍历NPC数组 检查是否需要生成NPC
//        如果有NPC的isLife为0 则根据生成概率20％为这个NPC重新初始化数据
//        根据难度和玩家等级随机生成NPC
//    参数: void
//    返回值: void
//*/
//void generateNPC();
//
//
///* 6.
//    负责人: 涛
//    功能: 处理玩家与NPC鱼的碰撞
//        检测玩家与NPC鱼的碰撞
//        若玩家等级>=NPC等级，吃掉NPC并加体型和分数
//        若玩家等级<NPC等级，扣血并进入无敌状态 标记无敌状态并计时开始
//    参数: void
//    返回值:
//        0表示正常
//        1表示玩家扣血
//*/
//void handleCollision();
//
//
///* 7.
//    负责人: 机构
//    功能: 检查游戏是否结束
//        限时模式：检查时间是否耗尽或分数是否达到目标
//        无尽模式：检查玩家是否死亡
//    参数: void
//    返回值:
//        0表示游戏继续
//        1表示游戏胜利
//        -1表示游戏失败
//*/
//int isGameOver();
//
//
//// 2025/5/23 新增
///* 10.
// * 负责人：小E
//    功能：模式选择界面
//            展示模式和难度，模式分为限时模式和无尽模式
//                            难度分为三个难度  简单  中等  困难
//            默认不选的话是限时简单（可根据Game全局变量来界定，load()函数默认是限时简单），
//            确认后进入游戏主循环，注意返回按键
//    参数：void
//    返回值：void
//*/
//void patternChangeView();
//
//
///* 12.
//    负责人: 喜洋洋
//    功能: 展示主菜单
//        显示 开始游戏 、游戏介绍、游戏设置和退出游戏
//        接收玩家输入并跳转到对应界面
//    参数: void
//    返回值: void
//*/
//void menuView();
//
//
///* 13.
//    负责人: 恺子
//    功能: 展示游戏介绍界面
//        两个选项   玩法介绍 调用howToPlyView()函数  团队介绍 调用teamView()函数
//    参数: void
//    返回值: void
//*/
//void introductionView();
//
///* 16.
//    负责人: 恺子
//    功能: 展示设置界面
//        允许玩家选择主题、调整音量
//        保存设置并返回主菜单
//    参数: void
//    返回值: void
//*/
//void settingsView();
//
//
///* 17.
//    负责人: 金金
//    功能: 渲染游戏画面
//        绘制背景、玩家鱼、NPC鱼
//        显示分数、时间、玩家状态（生命、体力）
//        处理无敌状态的闪烁效果
//    参数: void
//    返回值: void
//*/
//void renderGame();
//
//
///* 18.
//    负责人: 涛
//    功能: 展示游戏结束界面
//        显示胜利或失败信息（分数、耗时等）
//        提供返回主菜单或重新开始选项
//    参数:
//        result: 游戏结果（1:胜利，-1:失败）
//    返回值: void
//*/
//void gameOverView(int result);
//
//
///* 19.
//    负责人: 喜洋洋
//    功能: 游戏主循环
//        初始化游戏数据（调用init()）
//        每帧处理输入、更新状态、渲染画面
//        对应帧数时调用npc生成函数
//        对应帧数时 如果玩家处于无敌状态 需要实现闪烁效果
//        检查游戏是否结束并跳转到结束界面
//    参数: void
//    返回值: void
//*/
//void gameView();
//
//
///* 20.
//*  负责人：煊煊
//* 功能：暂停界面的view层，需要调用interruptGame()函数
//*       暂停则传值1，取消暂停则传值0
//* 参数：void
//* 返回值：void
//*/
//bool interruptGameView();
//
//// ---------------------------view-------------------------------------(floor)
//
//
//
////主函数
//int main() {
//    load();
//
//    initgraph(GRAPHWIDTH, GRAPHHEIGHT);
//
//    menuView();
//
//    return 0;
//}
//
//
//// 加载函数
//void load() {
//    setbkmode(TRANSPARENT);     //设置文字无背景
//
//    srand((unsigned int)time(NULL));    //创建随机数种子
//
//    musicVolume = 50;
//    MCIERROR error = mciSendString("open assets/music1.mp3 alias bgm", NULL, 0, NULL); // 打开bgm文件并设置别名
//    mciSendString("setaudio bgm volume to 50", NULL, 0, NULL);   // 默认音量50
//    mciSendString("play bgm repeat", NULL, 0, NULL);    // 播放文件
//    musicSwitch = true;
//
//    mciSendString("open assets/1.mp3 alias eat", NULL, 0, NULL);	// 吃鱼音效
//    mciSendString("open assets/2.mp3 alias hurt", NULL, 0, NULL);	//扣血音效
//}
//
////主界面
//void menuView() {
//    while (true) {
//        // 清除界面
//        cleardevice();
//
//        // 打印界面
//        IMAGE img_bk;	// 定义图片变量
//        loadimage(&img_bk, "assets/bk1.jpg", GRAPHWIDTH, GRAPHWIDTH, true);	//加载图片
//        putimage(0, 0, &img_bk);	// 输出图片
//
//        // 绘制"大鱼吃小鱼"
//        char title[] = "大鱼吃小鱼";
//        settextcolor(WHITE);
//        settextstyle(100, 0, "华文琥珀");
//        int hSpace = (GRAPHWIDTH - textwidth(title)) / 2;
//        int vSpace = (180 - textheight(title)) / 2;
//        outtextxy(hSpace, vSpace, "大鱼吃小鱼");
//
//        // 设置按钮格式
//        settextcolor(BLACK);
//        settextstyle(40, 0, "华文琥珀");
//        int w = 200, h = 70;	// w/2即half_width
//
//
//        // 绘制按钮 获取鼠标消息 判断用户点击位置 并进行相应处理
//        while (true) {
//            // 因为msg为全局变量，所以更改消息后需要把消息类型设置为0
//            msg.message = 0;
//
//            BeginBatchDraw();	// 开启双缓冲
//
//            peekmessage(&msg, EX_MOUSE);	//获取鼠标消息
//
//            // 进入游戏按钮 跳转到游戏界面 暂时不增加游戏模式拓展
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 180, w, h, "开始游戏")) {
//                EndBatchDraw();    //结束双缓冲
//                patternChangeView();
//                break;
//            }
//
//            // 游戏介绍按钮	跳转到介绍选择界面
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 290, w, h, "游戏介绍")) {
//                EndBatchDraw();    //结束双缓冲
//                introductionView();
//                break;
//            }
//
//            // 设置按钮	跳转到设置界面
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 400, w, h, "设    置")) {
//                EndBatchDraw();    //结束双缓冲
//                settingsView();
//                break;
//            }
//
//            // 退出游戏按钮 结束程序运行
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 510, w, h, "退出游戏")) exit(0);
//
//            EndBatchDraw();  //结束双缓冲
//        }
//    }
//}
//
//// 绘制按钮函数
//bool drawbutton(int x, int y, int w, int h, const char* text) {
//    // 绘制按钮背景
//    if (inArea(msg.x, msg.y, x, y, w, h)) setfillcolor(RGB(93, 107, 153));
//    else setfillcolor(RGB(230, 231, 232));		//设置填充颜色,同时实现变色效果
//    fillroundrect(x, y, x + w, y + h, 5, 5);	// 绘制圆角矩形
//
//    // 绘制按钮文本
//    int hSpace = (w - textwidth(text)) / 2;
//    int vSpace = (h - textheight(text)) / 2;
//    outtextxy(x + hSpace, y + vSpace, text);
//
//    // 判断玩家是否点击按钮
//    if (msg.message == WM_LBUTTONDOWN && inArea(msg.x, msg.y, x, y, w, h)) {
//        return true;
//    }
//    return false;
//}
//
//// 区域判断函数
//bool inArea(int mx, int my, int x, int y, int w, int h)
//{
//    if (mx > x && mx<x + w && my>y && my < y + h)
//    {
//        return true;
//    }
//    return false;
//}
//
//// 模式选择界面
//void patternChangeView() {
//    while (true) {
//        // 清除界面
//        cleardevice();
//
//        // 打印界面
//        IMAGE img_bk;	// 定义图片变量
//        loadimage(&img_bk, "assets/bk1.jpg", GRAPHWIDTH, GRAPHWIDTH, true);	//加载图片
//        putimage(0, 0, &img_bk);	// 输出图片
//
//        // 绘制"大鱼吃小鱼"
//        char title[] = "请选择游戏模式";
//        settextcolor(WHITE);
//        settextstyle(80, 0, "华文琥珀");
//        int hSpace = (GRAPHWIDTH - textwidth(title)) / 2;
//        int vSpace = (180 - textheight(title)) / 2;
//        outtextxy(hSpace, vSpace, "请选择游戏模式");
//
//        // 设置按钮格式
//        settextcolor(BLACK);
//        settextstyle(40, 0, "华文琥珀");
//        int w = 200, h = 70;	// w/2即half_width
//
//
//        // 绘制按钮 获取鼠标消息 判断用户点击位置 并进行相应处理
//        while (true) {
//            // 因为msg为全局变量，所以更改消息后需要把消息类型设置为0
//            msg.message = 0;
//
//            BeginBatchDraw();	// 开启双缓冲
//
//            peekmessage(&msg, EX_MOUSE);	//获取鼠标消息
//
//            // 进入游戏按钮 跳转到游戏界面 暂时不增加游戏模式拓展
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 180, w, h, "限时模式")) {
//                EndBatchDraw();    //结束双缓冲
//                game.pattern = 1;
//                difficultySelectionView();
//                break;
//            }
//
//            // 游戏介绍按钮	跳转到介绍选择界面
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 290, w, h, "无尽模式")) {
//                EndBatchDraw();    //结束双缓冲
//                game.pattern = 2;
//                difficultySelectionView();
//                break;
//            }
//
//            // 返回按钮 结束程序运行
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 400, w, h, "返    回")) return;
//
//            EndBatchDraw();  //结束双缓冲
//        }
//    }
//}
//
//// 难度选择界面
//void difficultySelectionView() {
//    while (true) {
//        // 清除界面
//        cleardevice();
//
//        // 打印界面
//        IMAGE img_bk;	// 定义图片变量
//        loadimage(&img_bk, "assets/bk1.jpg", GRAPHWIDTH, GRAPHWIDTH, true);	//加载图片
//        putimage(0, 0, &img_bk);	// 输出图片
//
//        // 绘制"大鱼吃小鱼"
//        char title[] = "请选择游戏难度";
//        settextcolor(WHITE);
//        settextstyle(100, 0, "华文琥珀");
//        int hSpace = (GRAPHWIDTH - textwidth(title)) / 2;
//        int vSpace = (180 - textheight(title)) / 2;
//        outtextxy(hSpace, vSpace, "请选择游戏难度");
//
//        // 设置按钮格式
//        settextcolor(BLACK);
//        settextstyle(40, 0, "华文琥珀");
//        int w = 200, h = 70;	// w/2即half_width
//
//
//        // 绘制按钮 获取鼠标消息 判断用户点击位置 并进行相应处理
//        while (true) {
//            // 因为msg为全局变量，所以更改消息后需要把消息类型设置为0
//            msg.message = 0;
//
//            BeginBatchDraw();	// 开启双缓冲
//
//            peekmessage(&msg, EX_MOUSE);	//获取鼠标消息
//
//            // 进入游戏按钮 跳转到游戏界面 暂时不增加游戏模式拓展
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 180, w, h, "简    单")) {
//                EndBatchDraw();    //结束双缓冲
//                game.degree = 0;
//                gameView();
//                break;
//            }
//
//            // 游戏介绍按钮	跳转到介绍选择界面
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 290, w, h, "普    通")) {
//                EndBatchDraw();    //结束双缓冲
//                game.degree = 1;
//                gameView();
//                break;
//            }
//
//            // 设置按钮	跳转到设置界面
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 400, w, h, "困    难")) {
//                EndBatchDraw();    //结束双缓冲
//                game.degree = 2;
//                gameView();
//                break;
//            }
//
//            // 退出游戏按钮 结束程序运行
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 510, w, h, "返    回")) return;
//
//            EndBatchDraw();  //结束双缓冲
//        }
//    }
//}
//
//// 游戏界面
//void gameView() {
//    // 初始化游戏数据
//    init();
//
//    //主循环
//    while (true) {
//        BeginBatchDraw();
//
//        // 清除界面
//        cleardevice();
//
//        // 打印界面
//        IMAGE img_bk;	// 定义图片变量
//        loadimage(&img_bk, "assets/bk1.jpg", GRAPHWIDTH, GRAPHWIDTH, true);	//加载图片
//        putimage(0, 0, &img_bk);	// 输出图片
//
//        peekmessage(&msg, EX_MOUSE);	//获取鼠标消息
//
//        settextcolor(BLACK);
//        settextstyle(30, 0, "华文琥珀");
//        int w = 100, h = 50;
//
//        //暂停按钮
//        if (drawbutton(GRAPHWIDTH - 110, 10, w, h, "暂停")) {
//            EndBatchDraw();
//            if (interruptGameView()) break;
//        }
//
//        // 更新NPC
//        generateNPC();
//
//        // 处理玩家移动和冲刺
//        updatePlayer();
//
//        // 碰撞检查
//        handleCollision();
//
//        //渲染
//        renderGame();
//
//        //判断游戏是否结束
//        int result = isGameOver();
//        if (result != 0) {
//            EndBatchDraw();
//            gameOverView(result);
//            return;
//        }
//
//        FlushBatchDraw();
//
//        // 更新时间
//        game.now = clock();
//        game.lostTime = difftime(game.now, game.begin);
//
//        EndBatchDraw();
//    }
//}
//
//// 游戏数据初始化函数
//void init() {
//    // 初始化玩家 玩家默认在地图中央生成
//    player.x = GRAPHWIDTH / 2;
//    player.y = GRAPHHEIGHT / 2;
//    player.k = 0.5;
//
//    player.dir = 0;		//默认玩家朝右
//    player.speed = PLAYERSPEED;		//拓展功能里速度会受体型影响 定义宏方便设置映射关系
//
//    player.energy = 60;
//    player.energyMax = 12000;
//
//    player.hp = 3;
//    player.hpMax = 3;
//    player._protected = false;
//
//    player.score = 0;
//
//    game.lostTime = PROSCRIBEDTIME;	// 可能多次作为判断条件 因此使用宏 方便多次调用
//    game.begin = time(nullptr);  // 获取当前时间 参数传入nullptr表示获取当前时间
//
//    for (int i = 0; i < NPCSMAX; i++) {
//        npc[i].isLife = false;
//    }
//}
//
//// 暂停界面
//bool interruptGameView()
//{
//    clock_t begin = clock();
//    setfillcolor(RGB(193, 232, 229));
//    fillroundrect(GRAPHWIDTH / 3, GRAPHHEIGHT / 3, GRAPHWIDTH * 2 / 3, GRAPHHEIGHT * 2 / 3, 10, 10);	// 绘制圆角矩形
//
//    outtextxy(GRAPHWIDTH / 3 + (GRAPHWIDTH / 3 - textwidth("游戏已暂停")) / 2, GRAPHHEIGHT / 3 + 20, "游戏已暂停");
//
//    settextcolor(BLACK);
//    settextstyle(30, 0, "华文琥珀");
//    int w = 160, h = 50;
//
//    while (true) {
//        peekmessage(&msg, EX_MOUSE);	//获取鼠标消息
//        BeginBatchDraw();
//        if (drawbutton(GRAPHWIDTH / 2 - w / 2, GRAPHHEIGHT * 2 / 3 - 70 * 2, w, h, "继续游戏")) {
//            EndBatchDraw();
//            clock_t end = clock();
//            clock_t divide = end - begin;       // 计算差值
//            game.begin += divide;
//            cleardevice();
//            return false;
//        }
//        if (drawbutton(GRAPHWIDTH / 2 - w / 2, GRAPHHEIGHT * 2 / 3 - 70, w, h, "回到主页")) {
//            EndBatchDraw();
//            return true;
//        }
//        EndBatchDraw();
//    }
//}
//
//// NPC更新函数
//void generateNPC() {
//    // 遍历数组
//    for (int i = 0; i < NPCSMAX; i++) {
//        if (npc[i].isLife == false || npc[i].x < -NPCGENERATEOFFENSE || npc[i].x > GRAPHWIDTH + NPCGENERATEOFFENSE) {
//            npc[i].isLife = true;
//            if (i % 2 == 0) npc[i].dir = 0, npc[i].x = -200;
//            else npc[i].dir = 1, npc[i].x = GRAPHWIDTH + 200;
//            int pmax = GRAPHHEIGHT - 150, pmin = 20;
//            npc[i].y = rand() % (pmax - pmin + 1) + pmin;
//            int smax = player.speed - 4, smin = player.speed - 7;
//            npc[i].speed = rand() % (smax - smin + 1) + smin;
//            npc[i].h = player.h * player.k + rand() % (21) - 5;	//15 -5
//        }
//        if (npc[i].dir == 0) npc[i].x += npc[i].speed;
//        else npc[i].x -= npc[i].speed;
//    }
//}
//
//// 控制玩家移动函数
//void updatePlayer() {
//    if (GetAsyncKeyState(' ') && player.energy > 0) {
//        player.speed = ENERGY_SPEED;
//        player.energy -= 2;//加速体力减少
//        player.energy = max(0, player.energy);//保证体力不低于0。
//    }
//    else if (player.energy < player.energyMax) {//如果松开空格并且体力未满，则体力增加，直到体力满
//        player.energy++;
//    }
//
//    // 检测W键按下，向上移动
//    if (GetAsyncKeyState('W')) {
//        player.y -= player.speed * 0.6;
//    }
//    // 检测S键按下，向下移动
//    else if (GetAsyncKeyState('S')) {
//        player.y += player.speed * 0.7;
//    }
//    // 检测A键按下，向左移动
//    else if (GetAsyncKeyState('A')) {
//        player.x -= player.speed;
//        if (player.dir == 0) player.dir = 1;
//    }
//    // 检测D键按下，向右移动
//    else if (GetAsyncKeyState('D')) {
//        player.x += player.speed;
//        if (player.dir == 1) player.dir = 0;
//    }
//
//    // 防止玩家出界
//    player.x = max(player.x, player.w * player.k / 2 * 0.9);
//    player.x = min(player.x, GRAPHWIDTH - player.w * player.k / 2 * 0.9);
//    player.y = max(player.x, player.h * player.k / 2 * 0.9);
//    player.y = min(player.x, GRAPHHEIGHT - player.h * player.k / 2 * 0.9);
//
//    player.speed = PLAYERSPEED;
//}
//
//// 碰撞处理函数
//void handleCollision()
//{
//    for (int i = 0; i < NPCSMAX; i++)
//        if (npc[i].isLife) {
//            if (checkCollision(i)) {
//                if (player.h * player.k >= npc[i].h) {
//                    mciSendString("play eat from 0", NULL, 0, NULL);	//播放音效
//                    npc[i].isLife = false;
//                    player.k += 0.015;
//                    player.score += 10;
//                }
//                else if (!player._protected) {
//                    mciSendString("play hurt from 0", NULL, 0, NULL);	//播放音效
//                    player.hp--;
//                    //printf("hp=%d\n",player.hp);
//                    player._protected = true;
//                    player._proBegin = time(nullptr);
//                }
//            }
//        }
//
//    //解除无敌状态
//    if (time(nullptr) - player._proBegin >= 2) player._protected = false;
//}
//
//// 碰撞检测函数
//bool checkCollision(int i) {
//    double h = npc[i].h;
//    double w = h * npc_AR[i % 5];
//
//    //逆时针找点
//    double x1 = npc[i].x, y1 = npc[i].y;
//
//    double k = 0.1;
//    double pw = player.w * player.k, ph = player.h * player.k;
//    double px = player.x + pw * (k / 2), py = player.y + ph * (k / 2);
//    double _pw = pw * (1 - k), _ph = ph * (1 - k);
//
//    if (inArea(x1, y1, px, py, _pw, _ph)) return true;
//    double x2 = x1, y2 = y1 + h;
//    if (inArea(x2, y2, px, py, _pw, _ph)) return true;
//    double x3 = x1 + w, y3 = y1 + h;
//    if (inArea(x3, y3, px, py, _pw, _ph)) return true;
//    double x4 = x1 + w, y4 = y1;
//    if (inArea(x4, y4, px, py, _pw, _ph)) return true;
//
//    return false;
//}
//
//// 游戏画面渲染函数
//void renderGame()
//{
//    // 清除界面
//    cleardevice();
//
//    // 打印界面
//    IMAGE img_bk;	// 定义图片变量
//    loadimage(&img_bk, "assets/bk1.jpg", GRAPHWIDTH, GRAPHWIDTH, true);	//加载图片
//    putimage(0, 0, &img_bk);	// 输出图片
//
//    // 绘制NPC
//    for (int i = 0; i < NPCSMAX; i++) {
//        IMAGE mask, img;
//        char mask_bath[100], img_bath[100];
//
//        int j = i % 5;
//
//        if (npc[i].dir == 0) {
//            sprintf(mask_bath, "assets/n%d_r_m.jpg", j);
//            sprintf(img_bath, "assets/n%d_r.jpg", j);
//        }
//        else {
//            sprintf(mask_bath, "assets/n%d_l_m.jpg", j);
//            sprintf(img_bath, "assets/n%d_l.jpg", j);
//        }
//
//        loadimage(&mask, mask_bath, npc[i].h * npc_AR[j], npc[i].h);
//        loadimage(&img, img_bath, npc[i].h * npc_AR[j], npc[i].h);
//
//        putimage(npc[i].x, npc[i].y, &mask, NOTSRCERASE);		//先绘制掩码图
//        putimage(npc[i].x, npc[i].y, &img, SRCINVERT);		//在绘制原型图
//    }
//
//    // 绘制玩家鱼（处理无敌状态的闪烁效果）
//    bool print = false;
//    // 如果玩家不无敌，那啥事没发生
//    if (player._protected == false) {
//
//    }
//    // 如果无敌时间到了，那么就不无敌了
//    else if (player._protected == true && getTime(player._proBegin, clock()) > PROTECTEDTIME) {
//        player._protected = false;
//    }
//    else {
//        // 无敌时间没到，就会考虑闪烁，主要是看一个回合倒没有
//        if (getTime(player.intervalBegin, clock()) >= PROTECTEDINTERVAL) {
//            player.intervalBegin = clock();
//            print = !print;
//        }
//    }
//    if (!print) {
//        // 绘制玩家
//        IMAGE img_player_mask;		//掩码图
//        IMAGE img_player;		//原图
//
//        char ipm_bath[100], ip_bath[100];
//
//        if (player.dir == 0) {
//            sprintf(ipm_bath, "assets/p%d_r_m.jpg", player.index);
//            sprintf(ip_bath, "assets/p%d_r.jpg", player.index);
//        }
//        else {
//            sprintf(ipm_bath, "assets/p%d_l_m.jpg", player.index);
//            sprintf(ip_bath, "assets/p%d_l.jpg", player.index);
//        }
//
//        loadimage(&img_player_mask, ipm_bath, player.w * player.k, player.h * player.k);
//        loadimage(&img_player, ip_bath, player.w * player.k, player.h * player.k);
//
//        putimage(player.x, player.y, &img_player_mask, SRCAND);		//先绘制掩码图
//        putimage(player.x, player.y, &img_player, SRCPAINT);	//在绘制原型图
//    }
//
//    // 显示分数
//    settextcolor(BLACK);
//    settextstyle(20, 0, _T("宋体"));
//    char scoreText[50];
//    sprintf(scoreText, "分数: %d", player.score);
//    outtextxy(20, 20, scoreText);
//
//    // 显示时间
//    if (game.pattern == 1)
//    {
//        char timeText[50];
//        sprintf(timeText, "剩余时间: %.1f秒", PROSCRIBEDTIME - getTime(game.begin, clock()));
//        outtextxy(20, 50, timeText);
//    }
//
//    // 显示生命值
//    char hpText[50];
//    sprintf(hpText, "生命: %d/%d", player.hp, player.hpMax);
//    outtextxy(20, 80, hpText);
//
//    // 显示体力值
//    char energyText[50];
//    sprintf(energyText, "体力: %d/%d", player.energy / 20, player.energyMax / 20);
//    outtextxy(20, 110, energyText);
//}
//
//// 判断游戏结束函数
//int isGameOver() {
//    // 判断 生命值，无论什么模式，生命值为0的话肯定就死了
//    if (player.hp <= 0) {
//        return -1;
//    }
//    // 若生命值不为0，且是无尽模式，那么就不管了
//    if (game.pattern == 2) {
//        return 0;
//    }
//    // 若生命值不为0，且是限时模式，那么就要来判断分数和时间了
//    if (game.pattern == 1) {
//        // 限时模式 的 情况
//        // 计算目前距离游戏刚开始的时间
//        double costTime = PROSCRIBEDTIME - getTime(game.begin, clock());
//        if (costTime <= 0) {
//            // 时间用完了，需要检查分数
//            if (player.score >= PROSCRIBEDSCORE) {
//                // 时间到了，分数达标，游戏胜利
//                return 1;
//            }
//            else {
//                // 时间到了，分数不够，游戏失败
//                return -1;
//            }
//        }
//        else {
//            // 时间没用完，无事发生
//            return 0;
//        }
//    }
//    return 0;
//}
//
//// 游戏结束画面
//void gameOverView(int result) {
//    setfillcolor(WHITE);
//
//    //设置文字颜色
//    settextcolor(BROWN);
//    //设置界面大小
//    int size_wide = GRAPHWIDTH / 3;
//    int size_high = GRAPHHEIGHT / 3;
//    //界面左上角x，y值
//    int l_x = (GRAPHWIDTH - size_wide) / 2;
//    int l_y = (GRAPHHEIGHT - size_high) / 2;
//    //界面右下角x，y值
//    int r_x = l_x + size_wide;
//    int r_y = l_y + size_high;
//    fillrectangle(l_x, l_y, r_x, r_y);
//    //文字大小
//    int hight_txt = size_high / 10;
//    int wight_txt = 10;
//    settextstyle(hight_txt, wight_txt, _T("微软雅黑"));
//    if (result == 1) {
//        //显示胜利
//        outtextxy(l_x + (r_x - l_x) / 3, l_y, "胜利");
//    }
//    else if (result == -1) {
//        //显示失败
//        outtextxy(l_x + (r_x - l_x) / 3, l_y, "失败");
//    }
//    //显示分数
//    char score[50] = "";
//    sprintf_s(score, "Score:%d", player.score);
//    outtextxy(l_x + (r_x - l_x) / 10, l_y + (r_y - l_y) / 3, score);
//    //显示耗时
//    char time[50] = "";
//    sprintf_s(time, "CostTime:%.0lf s", getTime(game.begin, clock()));
//    outtextxy(l_x + (r_x - l_x) / 2 + 10, l_y + (r_y - l_y) / 3, time);
//    //按q退出
//    outtextxy(l_x + (r_x - l_x) / 10, l_y + (r_y - l_y) / 2, "按q返回主菜单");
//    //按r重新玩
//    outtextxy(l_x + (r_x - l_x) / 2 + 10, r_y - (r_y - l_y) / 2, "按r重玩");
//
//    while (true) {
//        //这里EX_MOUSE是获取鼠标消息，加上EX_KEY可以判断键盘消息
//        if (peekmessage(&msg, EX_MOUSE | EX_KEY)) {
//            //按键状态 按下/弹起
//            if (msg.message == WM_KEYDOWN) {
//                //判断是那个键按下
//                if (msg.vkcode == 'Q' || msg.vkcode == 'q')
//                {
//                    menuView();
//                    break;
//                }
//                else if (msg.vkcode == 'R' || msg.vkcode == 'r') {
//                    gameView();
//                    break;
//                }
//            }
//        }
//    }
//
//}
//
//// 游戏介绍界面
//void introductionView() {
//    while (true) {
//        // 清除界面
//        cleardevice();
//
//        //// 打印界面
//        //IMAGE img_bk;	// 定义图片变量
//        //loadimage(&img_bk, "assets/background1.jpg", GraphWidth, GraphHeight, true);	//加载图片
//        //putimage(0, 0, &img_bk);	// 输出图片
//
//        // 绘制按钮 获取鼠标消息 判断用户点击位置 并进行相应处理
//        while (true) {
//            BeginBatchDraw();	// 开启双缓冲
//
//            peekmessage(&msg, EX_MOUSE);	//获取鼠标消息
//
//            settextcolor(WHITE);
//            settextstyle(40, 0, "华文琥珀");
//            int w = 200, h = 70;	// w/2即half_width
//
//            outtextxy(75, 50 + 45 * 0, "团队介绍");
//            outtextxy(75, 50 + 45 * 1, "组长:阿聪");
//            outtextxy(75, 50 + 45 * 2, "副组长:恺子");
//            outtextxy(75, 50 + 45 * 3, "监督官:小E");
//            outtextxy(75, 50 + 45 * 4, "信息官:涛");
//            outtextxy(75, 50 + 45 * 5, "信息官:桉");
//            outtextxy(75, 50 + 45 * 6, "技术官:机构");
//            outtextxy(75, 50 + 45 * 7, "技术官:煊煊");
//            outtextxy(75, 50 + 45 * 8, "产品经理:喜洋洋");
//            outtextxy(75, 50 + 45 * 9, "产品经理:金金");
//
//            outtextxy(400, 50 + 45 * 0, "玩法介绍");
//            outtextxy(400, 50 + 45 * 1, "按键操作：");
//            outtextxy(400, 50 + 45 * 2, "按WSAD控制鱼的移动");
//            outtextxy(400, 50 + 45 * 3, "游戏机制：");
//            outtextxy(400, 50 + 45 * 4, "玩家需要在规定时间内尽可能得到更多分");
//            outtextxy(400, 50 + 45 * 5, "玩家初始生命值（HP）为3");
//            outtextxy(400, 50 + 45 * 6, "玩家吃小鱼增加积分和体积");
//            outtextxy(400, 50 + 45 * 7, "吃大鱼HP减1获得2秒无敌帧");
//            outtextxy(400, 50 + 45 * 8, "通关条件：");
//            outtextxy(400, 50 + 45 * 9, "游戏结束时得分达到通关得分");
//
//            settextcolor(BLACK);
//
//            if (drawbutton(GRAPHWIDTH - w - 20, GRAPHHEIGHT - h - 20, w, h, "返回主页")) return;
//
//            EndBatchDraw();  //结束双缓冲
//        }
//    }
//}
//
//// 游戏设置界面
//void settingsView() {
//    while (true) {
//        // 清除界面
//        cleardevice();
//
//        // 打印界面
//        IMAGE img_bk;	// 定义图片变量
//        loadimage(&img_bk, "assets/background1.jpg", GRAPHWIDTH, GRAPHHEIGHT, true);	//加载图片
//        putimage(0, 0, &img_bk);	// 输出图片
//
//        char title[] = "设置";
//        settextcolor(WHITE);
//        settextstyle(100, 0, "华文琥珀");
//        int hSpace = (GRAPHWIDTH - textwidth(title)) / 2;
//        int vSpace = (180 - textheight(title)) / 2;
//        outtextxy(hSpace, vSpace, "设置");
//
//        // 设置按钮格式
//        settextcolor(BLACK);
//        settextstyle(40, 0, "华文行楷");
//        int w = 200, h = 70;	// w/2即half_width
//
//
//        // 绘制按钮 获取鼠标消息 判断用户点击位置 并进行相应处理
//        while (true) {
//            // 因为msg为全局变量，所以更改消息后需要把消息类型设置为0
//            msg.message = 0;
//
//            BeginBatchDraw();	// 开启双缓冲
//
//            peekmessage(&msg, EX_MOUSE);	//获取鼠标消息
//
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 180, w, h, "开关音乐")) {
//                EndBatchDraw();    //结束双缓冲
//                if (musicSwitch) {
//                    mciSendString("stop bgm", NULL, 0, NULL);
//                    musicSwitch = false;
//                }
//                else {
//                    mciSendString("play bgm repeat", NULL, 0, NULL);
//                    musicSwitch = true;
//                }
//                break;
//            }
//
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 290, w, h, "增大音乐")) {
//                EndBatchDraw();    //结束双缓冲
//                musicVolume += 5;
//                musicVolume = min(musicVolume, 1000);
//                char setbgm[100];
//                sprintf(setbgm, "setaudio bgm volume to %d", musicVolume);
//                mciSendString(setbgm, NULL, 0, NULL);
//                break;
//            }
//
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 400, w, h, "减小音乐")) {
//                EndBatchDraw();    //结束双缓冲
//                musicVolume -= 5;
//                musicVolume = max(musicVolume, 0);
//                char setbgm[100];
//                sprintf(setbgm, "setaudio bgm volume to %d", musicVolume);
//                mciSendString(setbgm, NULL, 0, NULL);
//                break;
//            }
//
//            if (drawbutton(GRAPHWIDTH / 2 - w / 2, 510, w, h, "返回主页")) return;
//
//            EndBatchDraw();  //结束双缓冲
//        }
//    }
//}