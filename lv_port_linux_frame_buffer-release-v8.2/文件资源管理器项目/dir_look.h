#ifndef _DIR_LOOK_H_
#define _DIR_LOOK_H_
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../lvgl/lvgl.h"
#include "../lvgl/demos/lv_demos.h"
#include "../lv_drivers/display/fbdev.h"
#include "../lv_drivers/indev/evdev.h"
#include <stdbool.h>
#include <dirent.h>  
#include <string.h> 
#define  DEFAULT_SHOW_DIR "/"
LV_FONT_DECLARE(my_kai_font_20)//字体


// 目录信息结构体（传递路径和界面控制指针）
typedef struct dir_btn_inf
{
    struct Ui_Ctrl * UC_P;       // 界面控制结构体指针
    char new_dir_name[512];      // 新目录路径

    //指针域
    struct dir_btn_inf * next;  // 指向下一个目录按钮信息结构体
    struct dir_btn_inf * prev;  // 指向上一个目录按钮信息结构体

} DBI, *DBI_P;


// 文件项信息结构体
typedef struct File_Btn_Info 
{
    char file_name[256];            // 文件名
    char full_path[512];            // 文件完整路径
    struct Ui_Ctrl * UC_P;          // 全局UI控制指针
    struct File_Btn_Info * next;    // 链表指针（用于管理多个文件项）

}FILE_BTN_INFO, *FBI_P;



//第一个界面的控件管理结构体
typedef struct Statr_UI
{
    lv_obj_t * start_ui;//容器控件 800*480

    lv_obj_t * beijing1;//背景图片控件

    lv_obj_t * tittle_lab;//主题标签

    lv_obj_t * annui;//进入按钮

    lv_obj_t * tittle_lab0;//进入按钮标签

}START_UI,*START_UI_P;


//第二个界面的控件管理结构体
typedef struct Dir_UI
{
    lv_obj_t * dir_ui;//容器控件 800*480

    lv_obj_t * dir_list;//目录控件
    lv_obj_t * file_ui;//文件控件

    lv_obj_t * file_ui_lu;//文件路径控件
    lv_obj_t * path_label; //路径的标签

    lv_obj_t * beijing2;//背景图片控件

    lv_obj_t * annui1;//返回按钮
    lv_obj_t * tittle_lab1;//返回按钮标签

    lv_obj_t * annui2;//退出按钮
    lv_obj_t * tittle_lab2;//退出按钮标签

    lv_obj_t * img_ui;//第二个界面衍生出来的界面

}DIR_UI,*DIR_UI_P;


//第三个界面的控件管理结构体
typedef struct End_UI
{
    lv_obj_t * end_ui;//容器控件 800*480

    lv_obj_t * beijing3;//背景图片控件

    lv_obj_t * annui3;//返回按钮
    lv_obj_t * tittle_lab3;//返回按钮标签

    lv_obj_t * tittle_lab4;//中间显示标签

    lv_obj_t * annui4;//退出按钮
    lv_obj_t * tittle_lab5;//退出按钮标签

}END_UI,*END_UI_P;


//界面管理结构体
struct Ui_Ctrl
{
    START_UI_P start_ui_p;//第一个界面控件指针
    DIR_UI_P   dir_ui_p;  //第二个界面控件指针
    END_UI_P   end_ui_p;  //第三个界面控件指针

    DBI_P      dir_btn_list_head; //目录按钮链表头节点
    FBI_P      file_btn_list_head;//文件项链表头节点

};








int  Dir_Look_Running(void);

START_UI_P Show_Start_Ui(struct Ui_Ctrl * UC_P);   //显示第一个界面的函数
DIR_UI_P   Show_Dir_Ui(struct Ui_Ctrl * UC_P);     //显示第二个界面的函数
END_UI_P   Show_End_Ui(struct Ui_Ctrl * UC_P);     //显示第三个界面的函数

void Enter_Btn_Task(lv_event_t * e);    //进入按钮任务
void Dir_Btn_Task(lv_event_t * e);      //第二个界面返回按钮任务
void Exit_Btn_Task(lv_event_t * e);     //第二个界面退出按钮任务
void Back_Btn_Task(lv_event_t * e);     //第三个界面返回按钮任务
void Exit_Btn_tuichu(lv_event_t * e);   //第三个界面退出按钮任务
void File_Btn_Task(lv_event_t * e);     //文件按钮555.jpg点击事件函数
void close_btn_event_cb(lv_event_t *e); //关闭按钮事件回调函数

bool Show_Dir_List(const char * obj_dir_path,struct Ui_Ctrl * UC_P);// 显示指定目录下的文件夹，第一次默认显示根目录下
void Dir_Btn_Task1(lv_event_t * e);     //目录按钮点击事件函数

// 链表操作函数
DBI_P Create_Node(void);                         // 创建节点
bool  Head_Add_Node(DBI_P head, DBI_P new_node); // 目录链表头插法
bool  Destory_Dir_Btn_List(DBI_P head);          // 目录链表销毁

bool  File_Head_Add_Node(FBI_P *head, FBI_P new_node); // 文件链表头插法
bool  Destory_File_Btn_List(FBI_P *head);              // 文件链表销毁
static FBI_P Create_File_Square_Item(const char *file_name, 
         const char *full_path, struct Ui_Ctrl *UC_P); // 创建文件项








#endif