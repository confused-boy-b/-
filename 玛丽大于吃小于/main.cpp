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
//
//
// //------宏函数
//
// // 计算end到begin的时间，单位为秒，double类型，begin和end都是clock_t类型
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
//    {""},
//    {""}
//};
//
//// NPC鱼的图片      鱼头向右   --->   dir 1
//char NPCImageDirPositive[NPCIMAGECOUNT][128] = {
//    {""},
//    {""}
//};
//
//// 背景的图片
//#define BACKGIMAGECOUNT 50
//char backgimages[BACKGIMAGECOUNT][128] = {
//    {""},
//    {""}
//};
//
//// 玩家鱼的图片       dir -1 向左 <--
//#define PLAYERIMAGECOUNT 20
//char playerImageDirNegative[PLAYERIMAGECOUNT][128] = {
//        {""},
//        {""}
//};
//// 玩家鱼的图片       dir 1 向右 -->
//char playerImageDirPositive[PLAYERIMAGECOUNT][128] = {
//        {""},
//        {""}
//};
//
//
//
////----------游戏数据相关
//
//// NPC鱼的数量上限
//#define NPCSMAX 20
//// NPC鱼的等级上限
//#define NPCSIZEAX 10
//// NPC鱼基础移动速度 
//#define SPEEDTOSIZE 3
//
//// 玩家鱼的冲刺速度
//#define ENERGY_SPEED 30
//
////鱼的基础高度尺寸  
//#define DEF_SIZE_H 30
////鱼的基础宽度尺寸(待修改) 要根据图片的实际比例进行调整
//#define DEF_SIZE_W 60
////鱼的尺寸倍率: 基础尺寸*1.2 ^(等级-1)  比如基础尺寸高度30 6级鱼的高度尺寸就是74
//#define SIZE_MUL 1.2
//
//// 不同难度 生成比玩家等级高的鱼概率 
//#define EASY 0.4
//#define NORMAL 0.6
//#define HARD 0.8
//
//
//// 无敌闪烁频率
//#define PROTECTEDINTERVAL 0.20
//// 无敌时间  扣血后无敌2秒
//#define PROTECTEDTIME 2
//
//// 限时模式规定的分数
//#define PROSCRIBEDSCORE 150.00
//// 限时模式规定的时间(单位：秒)
//#define PROSCRIBEDTIME 120.00
//
//
//// NPC鱼生成偏移量
//#define NPCGENERATEOFFENSE 50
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
//    int image_negative;             // 定位i图片，鱼头想左 <--- dir <0(-1)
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
//    int image_negative;             // 定位i图片，鱼头想左 <--- dir <0(-1)
//
//    // 无敌
//    bool _protected;				// 是否处于无敌状态
//    clock_t _proBegin;          // 开始无敌的时间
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
//    time_t begin;
//    // 当前时间
//    time_t now;
//    // NPC鱼存放器
//    NPC NPCS[NPCSMAX];
//    // NPC鱼的数量以及最后一个NPC鱼下一个位置的索引
//    int index;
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
//void updatePlayer(char key);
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
//void interruptGame();
//
//// ---------------------------service-------------------------------------(floor)
//
//
//// ---------------------------view-------------------------------------(ceil)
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
//// ---------------------------view-------------------------------------(floor)
//
//
//int main() {
//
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
//        time_t nowTime = clock();
//        // 计算目前距离游戏刚开始的时间
//        double costTime = (double)(Game.begin - nowTime) / CLOCKS_PER_SEC;
//        if (costTime > PROSCRIBEDTIME) {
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
//int musicController()
//{
//    return 0;
//}
//
//void interruptGame()
//{
//}
//
//void patternChangeView()
//{
//}
//
//void musicControllerView()
//{
//}
//
//void menuView()
//{
//}
//
//
//
//void updatePlayer(char key)
//{
//}
//
//void generateNPC() {
//    // 遍历数组
//    for (int i = 0; i < Game.index; i++) {
//        if (Game.NPCS[i].isLife) {
//            continue;
//        }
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
//            Game.NPCS[i].speed = SPEEDTOSIZE;
//            // 根据难度来设置 size
//            int playerSize = Player.size;
//            if (Game.degree == 0) {
//                // 简单模式，20%概率比玩家大 
//                random = randomGenerate(1, 100);
//                if (random <= 20) {
//                    Game.NPCS[i].size = randomGenerate(playerSize + 1, NPCSIZEAX);
//                }
//                else {
//                    Game.NPCS[i].size = randomGenerate(1, playerSize);
//                }
//            }
//            else if (Game.degree == 1) {
//                // 普通模式，40%概率比玩家大 
//                random = randomGenerate(1, 100);
//                if (random <= 40) {
//                    Game.NPCS[i].size = randomGenerate(playerSize + 1, NPCSIZEAX);
//                }
//                else {
//                    Game.NPCS[i].size = randomGenerate(1, playerSize);
//                }
//            }
//            else  {
//                // 困难模式，60%概率比玩家大 
//                random = randomGenerate(1, 100);
//                if (random <= 60) {
//                    Game.NPCS[i].size = randomGenerate(playerSize + 1, NPCSIZEAX);
//                }
//                else {
//                    Game.NPCS[i].size = randomGenerate(1, playerSize);
//                }
//            }
//        }
//    }
//}
//
//void updateNPCs()
//{
//}
//
//int handleCollision()
//{
//    return 0;
//}
//
//
//
