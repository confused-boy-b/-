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
//
////------宏函数
//
//// 计算end到begin的时间，单位为秒，double类型，begin和end都是clock_t类型
//#define getTime(begin, end) ((double)(end - begin) / CLOCKS_PER_SEC)
//
//
//
////------宏函数
//
//
////-----------系统数值
////每秒10帧  每帧100毫秒
//// 帧数决定的是view类
//#define FPS 10
//// 图形化界面的宽和高
//#define GRAPHWIDTH 1000
//#define GRAPHHEIGHT 500
//
////---------图片相关
//
//
//// NPC鱼的图片      鱼头向左   <---   dir -1
//#define NPCIMAGECOUNT 20
//char NPCImageDirNegative[NPCIMAGECOUNT][128] = {
//    {"res\\5_left.jpg"},
//    {""}
//};
//
//// NPC鱼的图片      鱼头向右   --->   dir 1
//char NPCImageDirPositive[NPCIMAGECOUNT][128] = {
//    {"res\\5_right.jpg"},
//    {""}
//};
//
//// NPC鱼的图片 掩码      鱼头向左   <---   dir -1
//char NPCImageDirNegativeBASE[NPCIMAGECOUNT][128] = {
//    {"res\\5_left_y.jpg"},
//    {""}
//};
//
//// NPC鱼的图片      鱼头向右   --->   dir 1
//char NPCImageDirPositiveBASE[NPCIMAGECOUNT][128] = {
//    {"res\\5_right_y.jpg"},
//    {""}
//};
//
//// 背景的图片
//#define BACKGIMAGECOUNT 50
//char backgimages[BACKGIMAGECOUNT][128] = {
//    {"res\\bk.jpg"},
//    {""}
//};
//
//// 玩家鱼的图片       dir -1 向左 <--
//#define PLAYERIMAGECOUNT 20
//char playerImageDirNegative[PLAYERIMAGECOUNT][128] = {
//        {"res\\0_left.jpg"},
//        {""}
//};
//// 玩家鱼的图片       dir 1 向右 -->
//char playerImageDirPositive[PLAYERIMAGECOUNT][128] = {
//        {"res\\0_right.jpg"},
//        {""}
//};
//// 玩家鱼的图片 掩码      dir -1 向左 <--
//char playerImageDirNegativeBASE[PLAYERIMAGECOUNT][128] = {
//        {"res\\0_left_y.jpg"},
//        {""}
//};
//// 玩家鱼的图片 掩码      dir 1 向右 -->
//char playerImageDirPositiveBASE[PLAYERIMAGECOUNT][128] = {
//        {"res\\0_right_y.jpg"},
//        {""}
//};
//
//
//// 定义图片资源管理器
//IMAGE bkimages[BACKGIMAGECOUNT];
//IMAGE npcImagesNegative[NPCIMAGECOUNT];  // NPC鱼向左的图片
//IMAGE npcImagesPositive[NPCIMAGECOUNT];  // NPC鱼向右的图片
//IMAGE playerImageNegative[PLAYERIMAGECOUNT];//玩家鱼向左的图片
//IMAGE playerImagePositive[PLAYERIMAGECOUNT];//玩家鱼向右的图片
//IMAGE npcImagesNegativeBase[NPCIMAGECOUNT];  // NPC鱼向左的图片 掩码
//IMAGE npcImagesPositiveBase[NPCIMAGECOUNT];  // NPC鱼向右的图片 掩码
//IMAGE playerImageNegativeBase[PLAYERIMAGECOUNT];//玩家鱼向左的图片 掩码
//IMAGE playerImagePositiveBase[PLAYERIMAGECOUNT];//玩家鱼向右的图片 掩码
//IMAGE backgroundImageBase[BACKGIMAGECOUNT]; // 背景图片
//
//
////----------游戏数据相关
//
//// NPC鱼的数量上限
//#define NPCSMAX 20
//// NPC鱼的体型上限
//#define NPCSIZEMAX 10
//
//// NPC鱼基础移动速度 
//#define SPEEDTOSIZE 5
//// 玩家鱼的冲刺速度
//#define ENERGY_SPEED 10
//
////鱼的基础高度尺寸  
//#define DEF_SIZE_H 30
////鱼的基础宽度尺寸(待修改) 要根据图片的实际比例进行调整
//#define DEF_SIZE_W 60
////鱼的尺寸倍率: 基础尺寸*1.2 ^(等级-1)  比如基础尺寸高度30 6级鱼的高度尺寸就是74
//#define SIZE_MUL 1.2
//
//// 玩家鱼的体型上限
//#define PLAYERSIZEMAX 555
//
//
//// 无敌闪烁频率
//#define PROTECTEDINTERVAL 0.20
//// 无敌时间  扣血后无敌2秒
//#define PROTECTEDTIME 2.00
//
//// 限时模式规定的分数
//#define PROSCRIBEDSCORE 150.00
//// 限时模式规定的时间(单位：秒)
//#define PROSCRIBEDTIME 60.10
//
//
//// NPC鱼生成偏移量
//#define NPCGENERATEOFFENSE 50
//
//
//
//// -------------------------数据设计----------------------------------------(ceil)
//
//
//
///* NPC鱼的结构体
//*/
//typedef struct {
//    int x;									// NPC的x坐标
//    int y;									// NPC的y坐标
//    int speed;									// NPC鱼的移动速度
//    int size;                           // 体型
//
//    // 图片相关
//    int dir;					//目前玩家鱼的朝向
//    int image_positive;              // 定位图片，鱼头向右 ---> dir >0(+1)
//    int image_positive_base;        // 定位图片，掩码
//    int image_negative;             // 定位i图片，鱼头向左 <--- dir <0(-1)
//    int image_negative_base;         // 定位图片，掩码
//
//    int isLife; 								//是否存活 0表示死亡 1表示存活如果NPC死亡 在下次生成NPC判断时重新为该NPC初始化
//} NPC;
//
//
///* 玩家鱼的结构体
//*/
//typedef struct {
//    // 属性
//    int x, y;						// 玩家鱼的x, y坐标
//    int dirX;
//    int dirY;
//    int speed;
//    int size;							// 玩家鱼的体型
//    int hpMax;							// 玩家鱼的生命值上限
//    int hp;								// 当前玩家鱼的生命值 (可以碰到等级高于自己鱼的次数)
//    int energy;						// 当前体力值
//    int energyMax;				// 玩家鱼的体力值上限
//
//    // 图片相关
//    int dir;					//目前玩家鱼的朝向
//    int image_positive;              // 定位图片，鱼头向右 ---> dir >0(+1)
//    int image_positive_base;        // 定位图片，鱼头向右，掩码
//    int image_negative;             // 定位i图片，鱼头向左 <--- dir <0(-1)
//    int image_negative_base;    // 定位图片，鱼头向左，掩码
//
//    // 无敌
//    bool _protected;				// 是否处于无敌状态
//    clock_t _proBegin;          // 开始无敌的时间
//    clock_t intervalBegin;
//    int interval;                   // 用来标记是否需要打印或不打印来实现闪烁效果
//} player;
//
//
//// 音量控制，若musicSwitch为0则表示音量很小(这样可能会避免关闭打开就重置了)，
////		若musicSwitch为1则表示音量打开，然后根据musicControl设定的音量大小调节音量
//int musicSwitch;
//int musicControl;		// musicControl的大小为[1~100]
//
//
///* 关卡的结构体
//*/
//
//struct GameController {
//    // 当前选择的模式
//    int pattern;		// 0 表示 未设置  1 表示 限时模式  2 表示 无尽模式
//    // 当前选择的难度
//    int degree;   //0 1 2对应简单 普通 困难
//    // 当前分数
//    int score;
//    // 目标分数
//    int targetSco;
//    // 游戏剩余的时间
//    double lostTime;
//    // 开始游戏的时间
//    clock_t begin;
//    // 当前时间
//    clock_t now;
//    // NPC鱼存放器
//    NPC NPCS[NPCSMAX];
//
//
//
//};
//
//
//// 玩家鱼全局变量
//player Player;
//NPC npc;
//// 关卡全局遍历
//GameController Game;
//
//
//
//// -------------------------数据设计----------------------------------------(floor)
//
//
//// ---------------------------service-------------------------------------(ceil)
//
//
//
//// 2025/5/23 新增
///* 9.
// * 负责人：桉
//* 功能：随机数生成器
//*               输入一个上限和下限，要求随机生成并返回一个在这两个范围之内的数，即[low, heigh]
//* 参数：int low
//*           int heigh
//* 返回值：int
//*/
//int randomGenerate(int low, int hiegh);
//
//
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
///* 5.
//    负责人: 煊煊
//    功能: 更新NPC鱼状态
//        更新所有存活NPC鱼的位置（根据速度和方向）
//        处理NPC鱼边界情况(设isLife为0)
//    参数: void
//    返回值: void
//*/
//void updateNPCs();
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
//int handleCollision();
//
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
///* 8.
//* 开发者：桉
//*  功能：管理音乐
//*		检查 musicSwitch，如果是0则将音乐大小调到0(不是关闭音乐)
//*			若其为1则根据musicControl的大小进行调整音乐大小
//*  参数：void
//*  返回值：0 当前音量为0
//*               1 当前音量不为0
//*/
//int musicController();
//
//
//
//
///*
//    负责人：机构
//    功能：实现暂停功能，
//    参数：void
//    返回值：void
//*/
//// void interruptGame();
//
//
/////////////////////////////////////////////////
/////////////////////////////////////////
//////////////////////////////
///////// 拓展内容
//
//
///////// 拓展内容
/////////////////////////////
//////////////////////////////////////////
//////////////////////////////////////////////////
//
//
//// ---------------------------service-------------------------------------(floor)
//
//
//// ---------------------------view-------------------------------------(ceil)
//
//
/////////////////////////////////////////////////
/////////////////////////////////////////
//////////////////////////////
///////// 拓展内容
//
//
///* 负责人：阿聪
// * 功能：实现天赋选择界面
// *              四种天赋选择两个天赋，默认会有选择，点击会取消选择，最多两个，可以不选
// *          确认后进入游戏界面
// * 参数：void
// * 返回值：void
//*/
//void talentView();
//
//
///* 负责人：阿聪
//* 功能：展示皮肤选择切换界面，可以试看
//* 参数：void
//* 返回值：void
//*/
//void skinChangView();
//
//
///* 负责人：喜洋洋
//* 功能：鼠标位置边框闪烁效果 矩形
//        鼠标在特定位置（矩形）的话，会边框闪烁，颜色是 
//* 参数：x1, y1, x2, y2分别表示左上角的坐标，以及右下角的坐标
//* 返回值：void
//*/
//void isInAreaEdge(int x1, int y1, int x2, int y2);
//
//
///* 负责人：恺子
//* 功能：鼠标位置边框闪烁效果 圆
//        鼠标在特定位置（圆）的话，会边框闪烁，颜色是***
//* 参数：圆心坐标x, y，以及半径r
//* 返回值：void
//*/
//void isInCircleEdge(int x, int y, int r);
//
//
//
//
///////// 拓展内容
/////////////////////////////
//////////////////////////////////////////
//////////////////////////////////////////////////
//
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
//
//// 2025/5/23 新增
///* 11.
// 负责人：金金
//    功能：音量调节快捷按键
//            展示画面，并调用musicController()函数，根据返回值进行画面改动
//            若无音乐，则是静音
//            若有音乐，则是不静音
//    参数：void
//    返回值：void
//*/
//void musicControllerView();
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
//
///* 14.
//    负责人: 恺子
//    功能: 展示玩法说明界面
//        显示游戏规则和操作说明
//        按返回键返回
//    参数: void
//    返回值: void
//*/
//void howToPlayView();
//
//
//// 2025/5/23 新增
///* 15.
//    负责人: 恺子
//    功能: 展示团队介绍界面
//        显示游戏规则和操作说明
//        按返回键返回
//    参数: void
//    返回值: void
//*/
//void teamView();
//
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
//void interruptGameView();
//
//
//
//
//
//
//
//
//
//// ---------------------------view-------------------------------------(floor)
//
//
//int main() {
//    initgraph(GRAPHWIDTH, GRAPHHEIGHT);
//    menuView();
//
//    return 0;
//}
//
//
//
//
//int isGameOver() {
//    // 判断 生命值，无论什么模式，生命值为0的话肯定就死了
//    if (Player.hp <= 0) {
//        return -1;
//    }
//    // 若生命值不为0，且是无尽模式，那么就不管了
//    if (Game.pattern == 2) {
//        return 0;
//    }
//    // 若生命值不为0，且是限时模式，那么就要来判断分数和时间了
//    if (Game.pattern == 1) {
//        // 限时模式 的 情况
//        // 计算目前距离游戏刚开始的时间
//        double costTime = PROSCRIBEDTIME - getTime(Game.begin, clock());
//        if (costTime <= 0) {
//            // 时间用完了，需要检查分数
//            if (Game.score >= Game.targetSco) {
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
//int musicController() {
//    if (musicSwitch == 0) { // 如果音乐关闭，将音量调到0
//        waveOutSetVolume((HWAVEOUT)-1, 0x0000); // 静音
//        return 0;
//    }
//    else {
//        unsigned int volume = (musicControl * 65535) / 100; //根据 musicControl 调整音量
//        waveOutSetVolume((HWAVEOUT)-1, volume | (volume << 16));
//        return 1;
//    }
//}
//
//
////-----
//void drawpattern_1() {
//    IMAGE i, j, k;
//    loadimage(&i, "res\\wujin.png", 200, 100);
//    loadimage(&j, "res\\xianshi.png", 200, 100);
//    loadimage(&k, "res\\fanhui.png", 200, 100);
//
//    putimage(200, 200, &j);
//    putimage(600, 200, &i);
//    putimage(20, 20, &k);
//}
//
//void drawpattern_2() {
//    IMAGE i, j, k, l;
//    loadimage(&i, "res\\jiandan.png", 200, 100);
//    loadimage(&j, "res\\zhongdeng.png", 200, 100);
//    loadimage(&k, "res\\kunnan.png", 200, 100);
//    loadimage(&l, "res\\fanhui.png", 200, 100);
//
//    putimage(100, 200, &i);
//    putimage(400, 200, &j);
//    putimage(700, 200, &k);
//    putimage(20, 20, &l);
//}
////-----
//
//void isInCircleEdge(int x, int y, int r)
//{// 闪烁边框检测函数
//    bool m = false;//通过m值的变换来控制边框颜色的切换
//    int di;//鼠标与圆心的距离的平方，这样可以避免开根号，只需在判断时候与r的平方对比即可
//    POINT pt;
//    COLORREF originalColor = getlinecolor(); // 获取进入函数时的初始颜色，以便后续鼠标移出切换为原来的颜色
//    while (true) {
//        GetCursorPos(&pt);                // 实时获取屏幕坐标
//        ScreenToClient(GetHWnd(), &pt);   // 转换为窗口坐标
//
//        di = (pt.x - x) * (pt.x - x) + (pt.y - y) * (pt.y - y);//两点间距离公式，未开根号
//        if (di <= r * r) {
//            m = !m;
//            setlinestyle(PS_SOLID, 2);
//            setlinecolor(m ? RGB(255, 120, 0) : RGB(0, 255, 255)); // 颜色切换逻辑，橙色，青色
//            circle(x, y, r);//覆盖原来圆的边框以实现颜色切换
//            Sleep(50);                  // 控制闪烁频率
//            //甚至可以无限复制这个代码，实现4色，6色 2n色切换
//            setlinecolor(m ? RED : YELLOW);
//            circle(x, y, r);
//            Sleep(50);
//        }
//        else if (m) {                    // 移出时恢复状态
//            m = false;
//            setlinecolor(BLACK);
//            circle(x, y, r);
//        }
//    }
//}
//
//
//void patternChangeView() {
//    BeginBatchDraw();  // 开始双缓冲绘图
//    // 外层while选择模式
//    while (true) {
//        cleardevice();
//        drawpattern_1();
//        FlushBatchDraw();  // 刷新缓冲区，显示当前绘制内容
//
//        ExMessage msg;  // 使用ExMessage替代MOUSEMSG
//        while (peekmessage(&msg, EX_MOUSE)) {  // 使用peekmessage获取消息
//            if (msg.message == WM_LBUTTONDOWN) {
//                // 限时模式 (精确匹配图片位置和大小)
//                if (msg.x >= 200 && msg.x < 400 && msg.y >= 200 && msg.y < 300) {
//                    cleardevice();
//                    drawpattern_2();
//                    FlushBatchDraw();
//                    Game.pattern = 1;
//                    while (true) {
//                        while (peekmessage(&msg, EX_MOUSE)) {
//                            if (msg.message == WM_LBUTTONDOWN) {
//                                // 简单难度
//                                if (msg.x >= 100 && msg.x < 300 && msg.y >= 200 && msg.y < 300) {
//                                    Game.degree = 0;  // 设置难度
//                                    EndBatchDraw();
//                                    FlushBatchDraw();
//                                    gameView();
//                                }
//                                // 中等难度
//                                else if (msg.x >= 400 && msg.x < 600 && msg.y >= 200 && msg.y < 300) {
//                                    Game.degree = 1;  // 设置难度
//                                    EndBatchDraw();
//                                    FlushBatchDraw();
//                                    gameView();
//                                }
//                                // 困难难度
//                                else if (msg.x >= 700 && msg.x < 900 && msg.y >= 200 && msg.y < 300) {
//                                    Game.degree = 2;  // 设置难度
//                                    EndBatchDraw();
//                                    FlushBatchDraw();
//                                    gameView();
//                                }
//                                // 返回
//                                else if (msg.x >= 20 && msg.x < 220 && msg.y >= 20 && msg.y < 150) {
//                                    EndBatchDraw();
//                                    FlushBatchDraw();
//                                    patternChangeView();
//                                }
//                            }
//                        }
//                        Sleep(10);  // 减少CPU占用
//                    }
//                }
//
//                // 无尽模式 (精确匹配图片位置和大小)
//                else if (msg.x >= 600 && msg.x < 800 && msg.y >= 200 && msg.y < 300) {
//                    cleardevice();
//                    drawpattern_2();
//                    FlushBatchDraw();
//                    Game.pattern = 2;
//                    while (true) {
//                        while (peekmessage(&msg, EX_MOUSE)) {
//                            if (msg.message == WM_LBUTTONDOWN) {
//                                // 简单难度
//                                if (msg.x >= 100 && msg.x < 300 && msg.y >= 200 && msg.y < 300) {
//                                    Game.degree = 0;  // 设置难度
//                                    Game.pattern = 2;  // 设置模式为无尽
//                                    EndBatchDraw();
//                                    gameView();
//                                }
//                                // 中等难度
//                                else if (msg.x >= 400 && msg.x < 600 && msg.y >= 200 && msg.y < 300) {
//                                    Game.degree = 1;  // 设置难度
//                                    Game.pattern = 2;  // 设置模式为无尽
//                                    EndBatchDraw();
//                                    gameView();
//                                }
//                                // 困难难度
//                                else if (msg.x >= 700 && msg.x < 900 && msg.y >= 200 && msg.y < 300) {
//                                    Game.degree = 2;  // 设置难度
//                                    Game.pattern = 2;  // 设置模式为无尽
//                                    EndBatchDraw();
//                                    gameView();
//                                }
//                                // 返回
//                                else if (msg.x >= 20 && msg.x < 220 && msg.y >= 20 && msg.y < 150) {
//                                    EndBatchDraw();
//                                    FlushBatchDraw();
//                                    patternChangeView();
//                                }
//                            }
//                        }
//                        Sleep(10);
//                    }
//                }
//
//                // 返回按钮
//                else if (msg.x >= 20 && msg.x < 220 && msg.y >= 20 && msg.y < 150) {
//                    EndBatchDraw();  // 结束双缓冲绘图
//                    menuView();
//                }
//            }
//        }
//        Sleep(10);  // 减少CPU占用
//    }
//    EndBatchDraw();  // 结束双缓冲绘图
//}
//
//
////-----
//bool inArea(int mx, int my, int x, int y, int w, int h)
//{
//    if (mx > x && mx<x + w && my>y && my < y + h)
//    {
//        return true;
//    }
//    return false;
//}
////-----
//
//
//void musicControllerView()//现在不阻塞了，但是那种拖动条改动声音大小我真的不太会orz
//{
//    bool running = true;
//    while (running)
//    {
//        cleardevice();
//        settextcolor(BLACK);
//        settextstyle(36, 0, _T("宋体"));
//        outtextxy(GRAPHWIDTH / 2 - 100, 50, _T("音量控制"));
//        int result = musicController();
//        // 显示当前音量状态
//        settextstyle(24, 0, _T("宋体"));
//        if (result == 0)
//        {
//            outtextxy(GRAPHWIDTH / 2 - 100, 150, _T("当前状态：静音"));
//        }
//        else
//        {
//            char volumeText[50];
//            sprintf(volumeText, "当前音量：%d%%", musicControl);
//            outtextxy(GRAPHWIDTH / 2 - 100, 150, volumeText);
//        }
//        outtextxy(GRAPHWIDTH / 2 - 200, 250, _T("按上下键调节音量，按M键切换静音，按ESC返回"));
//        if (_kbhit())
//        {
//            char key = _getch();
//            switch (key)
//            {
//            case 72:  // 上箭头
//                if (musicSwitch == 1)
//                {
//                    musicControl += 10;
//                    if (musicControl > 100) musicControl = 100;
//                }
//                break;
//            case 80:  // 下箭头
//                if (musicSwitch == 1)
//                {
//                    musicControl -= 10;
//                    if (musicControl < 0) musicControl = 0;
//                }
//                break;
//            case 'm':
//            case 'M':
//                musicSwitch = !musicSwitch;
//                break;
//            case 27:  // ESC
//                running = false;
//                break;
//            }
//        }
//        Sleep(1000 / FPS);
//    }
//}
//
//
//void menuView() {
//    // 初始化选择状态
//    Game.pattern = 1;   // 模式未选中
//    Game.degree = 0;   // 难度未选中
//    // 初始化图形窗口
//    // initgraph(GRAPHWIDTH, GRAPHHEIGHT);
//    // 加载背景图
//    IMAGE bg;
//    loadimage(&bg, _T("res\\bk.jpg"), GRAPHWIDTH, GRAPHHEIGHT, true);
//    putimage(0, 0, &bg);
//    while (true) {
//        // 文字样式
//        settextstyle(30, 0, _T("华文琥珀"));
//        setbkmode(TRANSPARENT);
//        // 左侧菜单 - 只剩3个选项：玩法说明、团队介绍、设置
//        settextcolor(RGB(0, 0, 0));
//        outtextxy(450, 200, _T("1.开始游戏"));
//        outtextxy(450, 280, _T("2. 游戏说明"));
//        outtextxy(450, 360, _T("3. 游戏设置"));
//        outtextxy(450, 440, _T("4.退出游戏"));
//        MOUSEMSG m = GetMouseMsg();
//        if (m.uMsg == WM_LBUTTONDOWN) {
//            int x = m.x, y = m.y;
//            if (x >= 450 && x <= 600) {
//                if (y >= 200 && y <= 230) {  // 开始游戏
//                    patternChangeView();
//                }
//                else if (y >= 280 && y <= 310) {  // 游戏介绍
//                    introductionView();
//                }
//                else if (y >= 360 && y <= 390) {  // 设置
//                    settingsView();
//                }
//            }
//            // 退出按钮点击（右侧）
//            if (x >= 450 && x <= 700 && y >= 440 && y <= 470) {
//                exit(0);
//            }
//        }
//    }
//
//}
//
//
////玩法说明函数
//void howToplayView() {
//    // musicControllerView();//调用打印音量函数
//    IMAGE backgroundimg;//加载图片
//    loadimage(&backgroundimg, _T("res\\backgroundimg.jpg"));
//    putimage(0, 0, &backgroundimg);
//    // 设置边框颜色为黑色
//    setlinecolor(BLACK);
//    rectangle(50, 50, 950, 450);
//    // 设置文字属性
//    settextcolor(BLACK);
//    setbkmode(TRANSPARENT);
//    settextstyle(25, 0, _T("宋体"));
//
//    // 文字起始坐标
//    int startX = 70;
//    int startY = 70;
//    int lineHeight = 40;
//
//    // 逐行写入玩法说明
//    outtextxy(startX, startY, _T("玩法介绍"));
//    startY += lineHeight;
//
//    // 按键说明
//    outtextxy(startX, startY, _T("[ 按键操作 ]"));
//    startY += lineHeight;
//    outtextxy(startX + 30, startY, _T("W/S/A/D - 上/下/左/右移动"));
//    startY += lineHeight;
//    outtextxy(startX + 30, startY, _T("SPACE   - 加速冲刺"));
//    startY += lineHeight;
//    outtextxy(startX + 30, startY, _T("ESC     - 暂停游戏"));
//    startY += lineHeight * 1.5;
//
//    // 核心机制
//    outtextxy(startX, startY, _T("[ 核心机制 ]"));
//    startY += lineHeight;
//    outtextxy(startX + 30, startY, _T("积分：吞噬小体型鱼增加积分，体型成长"));
//    startY += lineHeight;
//    outtextxy(startX + 30, startY, _T("HP  ：碰撞大体型鱼损失生命，触发无敌时间"));
//    startY += lineHeight;
//    outtextxy(startX + 30, startY, _T("SP  ：加速消耗能量，归零时无法冲刺"));
//    startY += lineHeight * 1.5;
//    //以下文字写不下控制台
//   /* // 游戏模式
//    outtextxy(startX, startY, _T("[ 限时模式 ]"));
//    startY += lineHeight;
//    outtextxy(startX + 30, startY, _T(" 倒计时机制，NPC鱼定时生成"));
//    startY += lineHeight;
//    outtextxy(startX + 30, startY, _T(" 达成目标积分即可通关"));
//    startY += lineHeight * 1.5;
//    outtextxy(startX, startY, _T("[ 无尽模式 ]"));
//    startY += lineHeight;
//    outtextxy(startX + 30, startY, _T(" 无时间限制，HP上限为1"));
//    startY += lineHeight;
//    outtextxy(startX + 30, startY, _T(" 阶段成长：体型达标后重置外观，解锁新天赋"));
//    startY += lineHeight;
//    outtextxy(startX + 30, startY, _T(" 动态难度：迷雾区域随阶段扩大"));*/
//
//    // 绘制装饰线
//    for (int i = 0; i < 10; i++) {
//        line(50, 50 + 40 * i, 950, 50 + 40 * i);
//    }
//    ExMessage msg;
//    while (true) {
//        if (peekmessage(&msg)) {//获取到信息
//            if (msg.message == WM_KEYDOWN) {//检测按下任意键返回上一级
//                introductionView();//返回上一级，游戏介绍
//            }
//        }
//    }
//}
//
//void introductionView() {
//    // initgraph(GRAPHWIDTH, GRAPHHEIGHT);
//    setbkcolor(RGB(157, 222, 244));
//    cleardevice();
//    // musicControllerView();//调用打印音量函数
//    IMAGE backgroundimg;//加载图片
//    loadimage(&backgroundimg, _T("res\\backgroundimg.jpg"));
//    putimage(0, 0, &backgroundimg);
//    // 设置边框颜色为黑色
//    BeginBatchDraw();
//    setlinecolor(BLACK);
//    // 游戏介绍矩形框
//    int Left1 = 300;
//    int Top1 = 100;
//    int Right1 = 700;
//    int Bottom1 = 200;
//    rectangle(Left1, Top1, Right1, Bottom1);
//    // 设置文字透明背景模式
//    setbkmode(TRANSPARENT);
//    // 设置文字颜色为黑色
//    settextcolor(BLACK);
//    // 设置字体为宋体，高度30像素
//    settextstyle(30, 0, _T("宋体"));
//
//    // 计算文本宽度和高度
//    int textWidth = textwidth("游戏介绍");
//    int textHeight = textheight("游戏介绍");
//    // 居中显示文本
//    outtextxy((Left1 + Right1) / 2 - textWidth / 2,
//        (Top1 + Bottom1) / 2 - textHeight / 2,
//        "游戏介绍");
//
//    // 玩法说明矩形框
//    int Left2 = 150;
//    int Top2 = 300;
//    int Right2 = 450;
//    int Bottom2 = 400;
//    rectangle(Left2, Top2, Right2, Bottom2);
//
//    textWidth = textwidth("玩法说明");
//    textHeight = textheight("玩法说明");
//    outtextxy((Left2 + Right2) / 2 - textWidth / 2,
//        (Top2 + Bottom2) / 2 - textHeight / 2,
//        "玩法说明");
//
//    // 团队介绍矩形框
//    int Left3 = 550;
//    int Top3 = 300;
//    int Right3 = 850;
//    int Bottom3 = 400;
//    rectangle(Left3, Top3, Right3, Bottom3);
//
//
//    textWidth = textwidth("团队介绍");
//    textHeight = textheight("团队介绍");
//    outtextxy((Left3 + Right3) / 2 - textWidth / 2,
//        (Top3 + Bottom3) / 2 - textHeight / 2,
//        "团队介绍");
//    // 设置字体为宋体，高度10像素
//    settextstyle(20, 0, _T("宋体"));
//    outtextxy(400, 450, _T("按任意键返回主菜单"));//
//
//    bool exitLoop = false;
//    ExMessage msg;
//    EndBatchDraw();
//    while (true) {
//        if (peekmessage(&msg)) {
//            if (msg.message == WM_LBUTTONDOWN) {
//                // 检查是否点击了“玩法说明”
//                if (msg.x >= Left2 && msg.x <= Right2 && msg.y >= Top2 && msg.y <= Bottom2) {//点击范围
//                    howToplayView();
//                    exitLoop = true;
//                }
//                // 检查是否点击了“团队介绍”
//                else if (msg.x >= Left3 && msg.x <= Right3 && msg.y >= Top3 && msg.y <= Bottom3) {
//                    teamView();
//                    exitLoop = true;
//                }
//            }
//            else if (msg.message == WM_KEYDOWN) {//检测按下任意键返回首页
//                menuView();//返回主菜单
//            }
//        }
//    }
//
//}
//
//
//
//void teamView() {
//    // musicControllerView();//调用打印音量函数
//    IMAGE backgroundimg;
//    loadimage(&backgroundimg, _T("res\\backgroundimg.jpg"));
//    putimage(0, 0, &backgroundimg);
//
//    // 设置文字透明背景模式
//    setbkmode(TRANSPARENT);
//    // 设置文字颜色为黑色
//    settextcolor(BLACK);
//    // 设置字体为宋体，高度30像素
//    settextstyle(30, 0, _T("楷体"));
//    for (int i = 0; i < 10; i++) {//打印一竖列连着9个小矩形
//        rectangle(50, 50 + 44 * i, 500, 44 + 44 * i);
//    }
//    outtextxy(112, 10, _T("码力全开小组成员"));
//    outtextxy(112, 55, _T("组长:阿聪"));
//    outtextxy(112, 50 + 45 * 1, _T("副组长:恺子"));
//    outtextxy(112, 50 + 45 * 2, _T("监督官:小E"));
//    outtextxy(112, 50 + 45 * 3, _T("信息官:涛"));
//    outtextxy(112, 50 + 45 * 4, _T("信息官:桉"));
//    outtextxy(112, 50 + 45 * 5, _T("技术官:机构"));
//    outtextxy(112, 50 + 45 * 6, _T("技术官:煊煊"));
//    outtextxy(112, 50 + 45 * 7, _T("产品经理:喜洋洋"));
//    outtextxy(112, 50 + 45 * 8, _T("产品经理:金金"));
//    outtextxy(400, 450, _T("按任意键返回上一级"));//
//    ExMessage msg;
//    while (true) {
//        if (peekmessage(&msg)) {//获取到信息
//            if (msg.message == WM_KEYDOWN) {//检测按下任意键返回上一级
//                introductionView();//返回上一级，游戏介绍
//            }
//        }
//    }
//
//}
//
//void settingsView() {
//    // musicControllerView();//调用打印音量函数
//    setbkcolor(RGB(157, 222, 244));
//    cleardevice();
//    BeginBatchDraw();
//    IMAGE backgroundimg;
//    loadimage(&backgroundimg, _T("res\\backgroundimg.jpg"));
//    putimage(0, 0, &backgroundimg);
//    setlinecolor(BLACK);
//    circle(293, 212, 30);
//    circle(706, 212, 30);
//    // 绘制六个矩形框
//    for (int i = 0; i < 6; i++) {
//        rectangle(333, 50 + 66 * i, 666, 110 + 66 * i);
//    }
//
//    // 设置字体属性
//    settextcolor(BLACK);
//    settextstyle(24, 0, _T("宋体"));
//    setbkmode(TRANSPARENT);
//    outtextxy(450, 50 + 20, _T("设置"));
//    outtextxy(450, 116 + 20, _T("背景音乐(点击切换)"));
//    outtextxy(450, 182 + 20, _T("音量"));
//    outtextxy(450, 248 + 20, _T("背景"));
//    outtextxy(450, 314 + 20, _T("皮肤"));
//    outtextxy(450, 380 + 20, _T("退出设置"));
//    settextstyle(50, 0, _T("宋体"));
//    outtextxy(283, 190, _T("+"));
//    outtextxy(696, 190, _T("-"));
//    ExMessage msg;
//    bool musictype = false;
//    bool isMusicPlaying = false; // 新增：标记当前是否有音乐在播放
//    EndBatchDraw();
//    while (true) {
//        // 先处理消息队列，再决定是否播放音乐
//        while (peekmessage(&msg)) {
//            if (msg.message == WM_LBUTTONDOWN) {
//                if (msg.x >= 333 && msg.x <= 666 && msg.y >= 380 && msg.y <= 440) {
//                    menuView();
//                }
//                else if (msg.x >= 333 && msg.x <= 666 && msg.y >= 116 && msg.y <= 176) {
//                    musictype = !musictype;
//                    if (musictype == false) {//点击背景音乐切换音乐
//                        mciSendString("close one", NULL, 0, NULL);
//                        mciSendString("open twobgm.mp3 alias two", NULL, 0, NULL);
//                        mciSendString("play two repeat", NULL, 0, NULL);
//                    }
//                    else  if (musictype == true) {//再次点击切换音乐
//                        mciSendString("close two", NULL, 0, NULL);
//                        mciSendString("open onebgm.mp3 alias one", NULL, 0, NULL);
//                        mciSendString("play one repeat", NULL, 0, NULL);
//                    }
//
//                }
//                else if (msg.x >= 260 && msg.x <= 323 && msg.y >= 182 && msg.y <= 242) {//左侧调节音量+
//                    if (musictype == false) {
//                        mciSendString("setaudio two volume to 1000", NULL, 0, NULL);
//                    }
//                    else {
//                        mciSendString("setaudio one volume to 1000", NULL, 0, NULL);
//                    }
//
//                }
//                else if (msg.x >= 676 && msg.x <= 763 && msg.y >= 182 && msg.y <= 242) {//右侧调节音量-
//                    if (musictype == false) {
//                        mciSendString("setaudio two volume to 300", NULL, 0, NULL);
//                    }
//                    else {
//                        mciSendString("setaudio one volume to 300", NULL, 0, NULL);
//                    }
//                }
//            }
//        }
//        Sleep(10);
//    }
//}
//
//
//void renderGame()
//{
//    cleardevice();
//    // 绘制背景
//    IMAGE backgroundimg;
//    loadimage(&backgroundimg, _T("res\\backgroundimg.jpg"));
//    putimage(0, 0, &backgroundimg);
//    // 绘制NPC鱼
//    for (int i = 0; i < NPCSMAX; i++)
//    {
//        if (Game.NPCS[i].isLife == 1)
//        {
//            double size = DEF_SIZE_H * pow(SIZE_MUL, Game.NPCS[i].size - 1);
//            char* imagePath = (Game.NPCS[i].dir > 0) ?
//                NPCImageDirPositive[Game.NPCS[i].image_positive] :
//                NPCImageDirNegative[Game.NPCS[i].image_negative];
//            IMAGE npcImage;
//            loadimage(&npcImage, imagePath, size, size * 0.6, true);
//            putimage(Game.NPCS[i].x - size / 2, Game.NPCS[i].y - size * 0.3, &npcImage, SRCPAINT);
//        }
//    }
//
//    // 绘制玩家鱼（处理无敌状态的闪烁效果）
//
//    bool print = false;
//    // 如果玩家不无敌，那啥事没发生
//    if (Player._protected == false) {
//
//    }
//    // 如果无敌时间到了，那么就不无敌了
//    else if (Player._protected == true && getTime(Player._proBegin, clock()) > PROTECTEDTIME) {
//        Player._protected = false;
//    }
//    else {
//        // 无敌时间没到，就会考虑闪烁，主要是看一个回合倒没有
//        if (getTime(Player.intervalBegin, clock()) >= PROTECTEDINTERVAL) {
//            Player.intervalBegin = clock();
//            print = !print;
//        }
//    }
//
//    if (!print) {
//        double size = DEF_SIZE_H * pow(SIZE_MUL, Player.size - 1);
//        char* imagePath = (Player.dir > 0) ?
//            playerImageDirPositive[Player.image_positive] :
//            playerImageDirNegative[Player.image_negative];
//        char* imagePath_base = (Player.dir > 0) ?
//            playerImageDirPositiveBASE[Player.image_negative_base] :
//            playerImageDirNegativeBASE[Player.image_negative_base];
//        IMAGE playerImage;
//        IMAGE playerImage_base;
//        loadimage(&playerImage, imagePath, size, size * 0.6, true);
//        loadimage(&playerImage_base, imagePath_base, size, size * 0.6, true);
//        putimage(Player.x - size / 2, Player.y - size * 0.3, &playerImage, SRCPAINT);
//    }
//
//    // 显示分数
//    settextcolor(BLACK);
//    settextstyle(20, 0, _T("宋体"));
//    char scoreText[50];
//    sprintf(scoreText, "分数: %d", Game.score);
//    outtextxy(20, 20, scoreText);
//
//    // 显示时间
//    if (Game.pattern == 1)
//    {
//        char timeText[50];
//        sprintf(timeText, "剩余时间: %.1f秒", PROSCRIBEDTIME - getTime(Game.begin, clock()));
//        outtextxy(20, 50, timeText);
//    }
//
//    // 显示生命值
//    char hpText[50];
//    sprintf(hpText, "生命: %d/%d", Player.hp, Player.hpMax);
//    outtextxy(20, 80, hpText);
//
//    // 显示体力值
//    char energyText[50];
//    sprintf(energyText, "体力: %d/%d", Player.energy / 20, Player.energyMax / 20);
//    outtextxy(20, 110, energyText);
//}
//
//
//void gameOverView(int result) {
//    setfillcolor(WHITE);
//    //这里设为透明背景
//    setbkmode(TRANSPARENT);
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
//    sprintf_s(score, "Score:%d", Game.score);
//    outtextxy(l_x + (r_x - l_x) / 10, l_y + (r_y - l_y) / 3, score);
//    //显示耗时
//    char time[50] = "";
//    sprintf_s(time, "CostTime:%.0lf s", getTime(Game.begin, clock()));
//    outtextxy(l_x + (r_x - l_x) / 2 + 10, l_y + (r_y - l_y) / 3, time);
//    //按q退出
//    outtextxy(l_x + (r_x - l_x) / 10, l_y + (r_y - l_y) / 2, "按q返回主菜单");
//    //按r重新玩
//    outtextxy(l_x + (r_x - l_x) / 2 + 10, r_y - (r_y - l_y) / 2, "按r重玩");
//    //定义消息结构体变量
//    ExMessage msg = { 0 };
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
//void gameView() {
//    // 初始化游戏数据
//    init();
//    // 记录开始时间
//    Game.begin = clock();
//    // 初始化
//    // musicControllerView();
//    setbkmode(TRANSPARENT);
//    BeginBatchDraw();
//    // 游戏主循环
//    while (true) {
//        // 接受输入
//        if (GetAsyncKeyState(VK_ESCAPE)) {//进入暂停界面 
//            interruptGameView();
//        }
//        generateNPC();     // 每帧尝试生成NPC
//        updatePlayer();  // 处理玩家移动和冲刺
//        updateNPCs();      // 移动NPC鱼
//        handleCollision(); // 检查碰撞情况
//        renderGame();      //渲染
//        //判断游戏是否结束
//        int result = isGameOver();
//        if (result != 0) {
//            EndBatchDraw();
//            gameOverView(result);
//            return;
//        }
//        FlushBatchDraw();
//        // 更新时间
//        Game.now = clock();
//        Game.lostTime = difftime(Game.now, Game.begin);
//    }
//    EndBatchDraw();
//}
//
//
//
//void interruptGameView()
//{
//    clock_t begin = clock();
//    ExMessage msg = { 0 };
//    while (true) {
//        BeginBatchDraw();
//        setfillcolor(RGB(200, 245, 245));
//        fillroundrect((GRAPHWIDTH - 250) / 2, 150, ((GRAPHWIDTH - 250) / 2) + 250, 150 + 200, 10, 10);
//        peekmessage(&msg, EX_MOUSE);
//        //绘制按钮
//        int x = (GRAPHWIDTH - 250) / 2 + 50;
//        int y = (GRAPHHEIGHT - 200) / 2 + 20;
//
//        if (inArea(msg.x, msg.y, x, y, 150, 50))
//        {
//            setfillcolor(RGB(173, 224, 234));
//        }
//        else
//        {
//            setfillcolor(WHITE);
//        }
//        fillroundrect(x, y, x + 150, y + 50, 10, 10);
//        if (inArea(msg.x, msg.y, x, y + 100, 150, 50))
//        {
//            setfillcolor(RGB(173, 224, 234));
//        }
//        else
//        {
//            setfillcolor(WHITE);
//        }
//        fillroundrect(x, y + 100, x + 150, y + 100 + 50, 10, 10);
//        //绘制按钮文本
//        setbkmode(TRANSPARENT);
//        settextstyle(24, 0, "宋体");
//        settextcolor(BLACK);
//        //继续游戏
//        int wshap = (150 - textwidth("继续游戏")) / 2;
//        int hshap = (50 - textheight("继续游戏")) / 2;
//        outtextxy(x + wshap, y + hshap, "继续游戏");
//        //返回主界面
//        int wshap1 = (150 - textwidth("返回主页")) / 2;
//        int hshap1 = (50 - textheight("返回主页")) / 2;
//        outtextxy(x + wshap1, y + 100 + hshap1, "返回主页");
//
//        if (msg.message == WM_LBUTTONDOWN) {
//            if (inArea(msg.x, msg.y, x, y, 150, 50)) {
//                clock_t end = clock();
//                // 计算差值
//                clock_t divide = end - begin;
//                Game.begin += divide;
//                cleardevice();
//                // 继续游戏 - 直接退出这个函数即可返回到游戏循环
//                return;
//            }
//            else if (inArea(msg.x, msg.y, x, y + 100, 150, 50)) {
//                // 返回主页
//                EndBatchDraw();
//                menuView();
//                return;
//            }
//        }
//
//        // 处理ESC键继续游戏
//        if (peekmessage(&msg, EX_KEY)) {
//            if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE) {
//                FlushBatchDraw();
//                return;
//            }
//        }
//        EndBatchDraw();
//        Sleep(10); // 减少CPU占用
//    }
//}
//
//
//int randomGenerate(int low, int high) {
//    //srand((unsigned)time(NULL));
//    // 初始化里设置随机数种子为当前时间
//    return rand() % (high - low + 1) + low;// 生成一个在[low, high]范围内的随机数
//}
//
//void load() {
//    //创建随机数种子
//    srand((unsigned int)time(NULL));
//    //默认音乐打开,为50%
//    musicSwitch = 0;
//    musicControl = 50;
//    //初始化界面
//    initgraph(GRAPHWIDTH, GRAPHHEIGHT, EX_SHOWCONSOLE);
//    setbkcolor(WHITE);
//    cleardevice();
//
//    //加载图片资源
//    for (int i = 0; i < BACKGIMAGECOUNT; i++)
//    {
//        loadimage(&bkimages[i], backgimages[i]);
//    }
//    for (int i = 0; i < NPCIMAGECOUNT; i++)
//    {
//        loadimage(&npcImagesNegative[i], backgimages[i]);
//        loadimage(&npcImagesPositive[i], backgimages[i]);
//    }
//    for (int i = 0; i < PLAYERIMAGECOUNT; i++)
//    {
//        loadimage(&playerImageNegative[i], backgimages[i]);
//        loadimage(&playerImagePositive[i], backgimages[i]);
//    }
//    //初始化全局状态
//    Game.pattern = 0;
//    Game.degree = 0;
//}
//
//void init() {
//    Player.x = getwidth() / 2;
//    Player.y = getheight() / 2;
//    Player.speed = 10;
//    Player.size = 2;
//    Player.energy = 60;
//    Player.energyMax = 12000;
//    Player.dir = 1;
//    Player._protected = false;
//    Player.hp = 100;
//    Player.hpMax = 100;
//    Player.image_negative = 0;
//    Player.image_positive = 0;
//    Player.image_positive_base = 0;
//    Player.image_positive_base = 0;
//    //关卡
//    Game.score = 0;
//    Game.targetSco = 100;
//
//    for (int i = 0; i < NPCSMAX; i++) {
//        Game.NPCS[i].isLife = 0;
//    }
//}
//
//void updatePlayer() {
//    //接收按键,检测是否按下对应按键
//    int keyW = GetAsyncKeyState('W') & 0x8000;
//    int keyA = GetAsyncKeyState('A') & 0x8000;
//    int keyS = GetAsyncKeyState('S') & 0x8000;
//    int keyD = GetAsyncKeyState('D') & 0x8000;
//    int keySpace = GetAsyncKeyState(' ') & 0x8000;//是否按下空格
//
//    int moveSpeed = (keySpace && Player.energy > 0) ? ENERGY_SPEED : SPEEDTOSIZE;//若按下空格并且体力>0，移动速度提升；
//
//    //若按空格加速则体力减小，只有松开空格体力才增大,体力值范围：0--energymax
//    if (moveSpeed == ENERGY_SPEED) {
//        Player.energy -= 2;//加速体力减少
//        if (Player.energy < 0) Player.energy = 0;//保证体力不低于0。
//    }
//    else if (!keySpace && Player.energy < Player.energyMax) {//如果松开空格并且体力未满，则体力增加，直到体力满
//        Player.energy++;
//    }
//
//    //改变玩家x,y
//    if (keyW) Player.y -= moveSpeed;
//    if (keyS) Player.y += moveSpeed;
//    if (keyA) {
//        Player.x -= moveSpeed;
//        Player.dir = -1;
//    }
//    if (keyD) {
//        Player.x += moveSpeed;
//        Player.dir = 1;
//    }
//
//    // 防止玩家出界
//    if (Player.x - Player.size < 0) Player.x = Player.size;//左边界
//    if (Player.x + Player.size > GRAPHWIDTH) Player.x = GRAPHWIDTH - Player.size;//右边界
//    if (Player.y - Player.size < 0) Player.y = Player.size;//上边界
//    if (Player.y + Player.size > GRAPHHEIGHT) Player.y = GRAPHHEIGHT - Player.size;//下边界
//}
//
//void generateNPC() {
//    // 遍历数组
//    for (int i = 0; i < NPCSMAX; i++) {
//        if (Game.NPCS[i].isLife == 1) {
//            continue;
//        }
//        Game.NPCS[i].image_negative = 0;
//        Game.NPCS[i].image_positive = 0;
//        Game.NPCS[i].image_positive_base = 0;
//        Game.NPCS[i].image_negative_base = 0;
//        int random = randomGenerate(1, 100);
//        // 生成随机数，让它来判断是否生成
//        if (random <= 20) {
//            // 满足概率，进行重新生成鱼
//            Game.NPCS[i].isLife = 1;
//            // 生成一个数，dir奇-1偶1
//            int randir = randomGenerate(1, 1000);
//            if (randir % 2 != 0) {
//                Game.NPCS[i].dir = -1;
//                Game.NPCS[i].x = GRAPHWIDTH + NPCGENERATEOFFENSE;
//                Game.NPCS[i].y = randomGenerate(NPCGENERATEOFFENSE, GRAPHHEIGHT - NPCGENERATEOFFENSE);
//            }
//            else {
//                Game.NPCS[i].dir = 1;
//                Game.NPCS[i].x = -NPCGENERATEOFFENSE;
//                Game.NPCS[i].y = randomGenerate(NPCGENERATEOFFENSE, GRAPHHEIGHT - NPCGENERATEOFFENSE);
//            }
//            int smax = Player.speed - 4, smin = Player.speed - 7;
//            Game.NPCS[i].speed = rand() % (smax - smin + 1) + smin;
//            // 根据难度来设置 size
//            // 若当前难度为0      20%
//            int check = randomGenerate(1, 100);
//            if (Game.degree == 0) {
//                if (check <= 20) {
//                    Game.NPCS[i].size = randomGenerate(Player.size , NPCSIZEMAX);
//                }
//                else {
//                    Game.NPCS[i].size = randomGenerate(1, Player.size);
//                }
//            }
//            else if (Game.degree == 1) {
//                if (check <= 40) {
//                    Game.NPCS[i].size = randomGenerate(Player.size, NPCSIZEMAX);
//                }
//                else {
//                    Game.NPCS[i].size = randomGenerate(1, Player.size);
//                }
//            }
//            else  {
//                if (check <= 40) {
//                    Game.NPCS[i].size = randomGenerate(Player.size, NPCSIZEMAX);
//                }
//                else {
//                    Game.NPCS[i].size = randomGenerate(1, Player.size);
//                }
//            }
//        }
//    }
//}
//
//void updateNPCs() {
//    for (int i = 0; i < NPCSMAX; i++) {
//        if (Game.NPCS[i].isLife == 1) {
//            // 根据方向更新NPC鱼的位置
//            Game.NPCS[i].x += 0.5 * Game.NPCS[i].speed * Game.NPCS[i].dir;
//            // 检查是否超出边界
//            double size = DEF_SIZE_H * pow(SIZE_MUL, Game.NPCS[i].size - 1);
//            if ((Game.NPCS[i].dir == -1 && Game.NPCS[i].x + size / 2 < 0) ||  // 向左移动超出左边界
//                (Game.NPCS[i].dir == 1 && Game.NPCS[i].x - size / 2 > GRAPHWIDTH)) {  // 向右移动超出右边界
//                Game.NPCS[i].isLife = 0;  // 标记为死亡
//            }
//            // 检查上下边界（虽然鱼主要水平移动，但也应该检查）
//            if (Game.NPCS[i].y - size / 2 < 0 || Game.NPCS[i].y + size / 2 > GRAPHHEIGHT) {
//                Game.NPCS[i].isLife = 0;
//            }
//        }
//    }
//}
//
//int handleCollision()
//{
//    for (int i = 0; i < NPCSMAX; i++) {
//        NPC* npc = &Game.NPCS[i];
//        //npc鱼左上角和原点的距离差值
//        double npc_l_x = npc->x - npc->size - 60;
//        double npc_l_y = npc->y - npc->size - 30;
//        //npc鱼右下角和原点的距离差值
//        double npc_r_x = npc->x + npc->size + 60;
//        double npc_r_y = npc->y + npc->size + 30;
//
//        //玩家左上角和原点的距离差值
//        double player_l_x = Player.x - Player.size - 40;
//        double player_l_y = Player.y - Player.size - 30;
//        //玩家右下角和原点的距离差值
//        double player_r_x = Player.x + Player.size + 60;
//        double player_r_y = Player.y + Player.size + 30;
//        if (npc_l_x< player_r_x && npc_l_x>player_l_x && ((npc_l_y > player_l_y && npc_l_y < player_r_y) || (npc_r_y > player_l_y && npc_r_y < player_r_y)) || (npc_r_x< player_r_x && npc_r_x>player_l_x && ((npc_r_y > player_l_y && npc_r_y < player_r_y) || (npc_l_y > player_l_y && npc_l_y < player_r_y)))) {
//            //如果npc鱼更小
//            if (npc->size <= Player.size) {
//                //分数++
//                Game.score++;
//                //体积增加
//                Player.size++;
//                //去除吃掉的鱼
//                Game.NPCS[i].isLife = 0;
//                Player.interval = 0;
//                return 0;
//            }
//            //如果npc鱼更大
//            else if (npc->size > Player.size) {
//                //处于非无敌状态
//                if (!Player._protected)
//                {
//                    Player.hp--;
//                    //标记无敌状态
//                    Player._protected = true;
//                    //记录无敌的开始时间
//                    Player._proBegin = clock();
//                    Player.intervalBegin = clock();
//                }
//            }
//        }
//        return 1;
//    }
//}
//
//
