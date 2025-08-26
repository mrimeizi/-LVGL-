#include "dir_look.h"

#define LV_USE_OPA 1  // 启用透明度功能（默认可能已启用）

//第一个界面显示
int  Dir_Look_Running(void)
{

    printf("这是我的LVGL 目录浏览器！\n");
    
    //定义一个 界面管理的结构体变量
    static struct Ui_Ctrl UC = {NULL,NULL,NULL,NULL};

    //创建目录按钮链表头节点
    UC.dir_btn_list_head = Create_Node();
    if(UC.dir_btn_list_head == (DBI_P)-1)
    {
        printf("创建链表头节点失败！\n");
        return -1;
    }

    //创建文件链表头节点
    UC.file_btn_list_head = NULL;
    

    //调用一个函数 显示第一个界面
    UC.start_ui_p = Show_Start_Ui(&UC);
    if(UC.start_ui_p == NULL)
    {
        printf("显示初始界面失败！\n");
        Destory_Dir_Btn_List(UC.dir_btn_list_head); // 失败时释放头节点
        return -1;
    }

    return 0;
}



//第一个界面进入按钮的 中断事件
void Enter_Btn_Task(lv_event_t * e)
{
    printf("删除第一个界面，显示第二个界面\n");

    //获取事件触发对象
    struct Ui_Ctrl * UC_P = (struct Ui_Ctrl *)e->user_data;

    //把第一个界面 删除
    if(UC_P->start_ui_p != NULL)
    {
        lv_obj_del(UC_P->start_ui_p->start_ui); //删除界面容器（连带所有子控件）
        free(UC_P->start_ui_p);                 //释放内存
        UC_P->start_ui_p = NULL;
    }

    //把第二个界面的结构体指针 存放给 界面控制结构体 == 显示第二个界面
    UC_P->dir_ui_p = Show_Dir_Ui(UC_P);

    return ;
}

//第二个界面返回按钮的 中断事件
void Dir_Btn_Task(lv_event_t * e)
{
    printf("删除第二个界面，显示第一个界面\n");

    //获取事件触发对象
    struct Ui_Ctrl * UC_P = (struct Ui_Ctrl *)e->user_data;

    //销毁目录按钮链表
    if(UC_P->dir_btn_list_head != NULL)
    {
        Destory_Dir_Btn_List(UC_P->dir_btn_list_head);
    }

    //销毁文件链表
    Destory_File_Btn_List(&UC_P->file_btn_list_head);
    

    //把第二个界面 删除
    if(UC_P->dir_ui_p != NULL)
    {
        lv_obj_del(UC_P->dir_ui_p->dir_ui); //删除界面容器（连带所有子控件）
        free(UC_P->dir_ui_p);               //释放内存
        UC_P->dir_ui_p = NULL;
    }

    //把第一个界面的结构体指针 存放给 界面控制结构体 == 显示第一个界面
    UC_P->start_ui_p =  Show_Start_Ui(UC_P);

    return ;
}

//第二个界面退出按钮的 中断事件
void Exit_Btn_Task(lv_event_t * e)
{
    printf("退出程序，显示第三个界面\n");

    //获取事件触发对象
    struct Ui_Ctrl * UC_P = (struct Ui_Ctrl *)e->user_data;

    //销毁目录按钮链表
    if(UC_P->dir_btn_list_head != NULL)
    {
        Destory_Dir_Btn_List(UC_P->dir_btn_list_head);
    }

    //销毁文件链表
    if (UC_P->file_btn_list_head != NULL) 
    {
        Destory_File_Btn_List(&UC_P->file_btn_list_head);
    }
    

    //把第二个界面 删除
    if(UC_P->dir_ui_p != NULL)
    {
        lv_obj_del(UC_P->dir_ui_p->dir_ui); //删除界面容器（连带所有子控件）
        free(UC_P->dir_ui_p);               //释放内存
        UC_P->dir_ui_p = NULL;
    }

    UC_P->end_ui_p = Show_End_Ui(UC_P);

    return ;
}

//第三个界面返回按钮的 中断事件
void Back_Btn_Task(lv_event_t * e)
{
    printf("返回第二个界面\n");

    //获取事件触发对象
    struct Ui_Ctrl * UC_P = (struct Ui_Ctrl *)e->user_data;

    //把第三个界面删除
    if(UC_P->end_ui_p != NULL)
    {
        lv_obj_del(UC_P->end_ui_p->end_ui); //删除界面容器（连带所有子控件）
        free(UC_P->end_ui_p);               //释放内存
        UC_P->end_ui_p = NULL;
    }

    //把第二个界面的结构体指针 存放给 界面控制结构体 == 显示第二个界面
    UC_P->dir_ui_p = Show_Dir_Ui(UC_P);

    return ;
}

//第三个界面退出按钮的 中断事件(完全退出)
void Exit_Btn_tuichu(lv_event_t * e)
{
    printf("退出程序\n");
    
    //获取事件触发对象
    struct Ui_Ctrl * UC_P = (struct Ui_Ctrl *)e->user_data;

    // 释放第三个界面资源
    if(UC_P->end_ui_p != NULL)
    {
        lv_obj_del(UC_P->end_ui_p->end_ui);
        free(UC_P->end_ui_p);
        UC_P->end_ui_p = NULL;
    }

    // 释放目录链表（含头节点）
    if(UC_P->dir_btn_list_head != NULL)
    {
        Destory_Dir_Btn_List(UC_P->dir_btn_list_head);
        free(UC_P->dir_btn_list_head);
        UC_P->dir_btn_list_head = NULL;
    }

    // 释放文件链表（之前遗漏）
    if(UC_P->file_btn_list_head != NULL)
    {
        Destory_File_Btn_List(&UC_P->file_btn_list_head);
    }

    // 终止程序，避免LVGL主循环继续运行
    exit(0); 
}






// 文件按钮点击事件
void File_Btn_Task(lv_event_t * e)
{
    // 1. 参数合法性检查
    if (e == NULL) return;
    
    FBI_P file_btn = (FBI_P)e->user_data;  // 获取文件信息（含路径和UI控制结构体）
    if (file_btn == NULL || file_btn->UC_P == NULL || file_btn->UC_P->dir_ui_p == NULL) 
    {
        printf("文件数据或UI控件无效\n");
        return;
    }
    struct Ui_Ctrl *UC_P = file_btn->UC_P;

    // 2. 隐藏目录浏览界面（第二个界面）
    lv_obj_add_flag(UC_P->dir_ui_p->dir_ui, LV_OBJ_FLAG_HIDDEN);

    // 3. 创建图片查看界面的根容器（全屏）
    lv_obj_t *img_ui = lv_obj_create(NULL);  // 独立容器，不依赖原有界面
    if (img_ui == NULL) 
    {
        printf("创建图片界面容器失败\n");
        return;
    }
    lv_obj_set_size(img_ui, LV_HOR_RES, LV_VER_RES);  // 全屏大小
    lv_obj_set_style_bg_color(img_ui, lv_color_hex(0xFFFFFF), LV_PART_MAIN);  // 白色背景

    // 4. 创建带关闭按钮的窗口（图片载体）
    lv_obj_t *img_win = lv_win_create(img_ui, 40);  // 窗口边框宽度
    if (img_win == NULL) 
    {
        lv_obj_del(img_ui);  // 失败时销毁容器
        return;
    }
    lv_obj_set_size(img_win, LV_HOR_RES, LV_VER_RES );  // 窗口全屏
    lv_obj_center(img_win);  // 窗口居中

    // 5. 添加关闭按钮（绑定退出事件）
    lv_obj_t *close_btn = lv_win_add_btn(img_win, LV_SYMBOL_CLOSE, 40);  // 关闭图标
    if (close_btn != NULL) 
    {
        lv_obj_add_event_cb(close_btn, close_btn_event_cb, LV_EVENT_CLICKED, file_btn);  // 传递文件信息
        lv_obj_set_style_pad_all(close_btn, 10, LV_PART_MAIN);  // 增大点击区域
    }

    // 6. 根据文件类型显示静态图片或GIF
    char *ext = strrchr(file_btn->full_path, '.');  // 获取文件扩展名

    // 增加路径合法性和窗口有效性检查，避免空指针访问
    if (!img_win) 
    {
        printf("错误：图片窗口句柄为空，无法显示图片\n");
        return;
    }
    if (!file_btn->full_path || strlen(file_btn->full_path) == 0) 
    {
        printf("错误：文件路径为空\n");
        lv_obj_del(img_ui);  // 销毁无效的图片界面
        return;
    }

    // 拼接带卷标的完整路径（解决路径格式问题，LVGL可能需要特定前缀）
    char full_img_path[512] = {0};
    strncpy(full_img_path, file_btn->full_path, sizeof(full_img_path) - 1);  // 直接使用已有路径

    if (ext != NULL) 
    {
        if (strcmp(ext, ".gif") == 0) 
        {  // 显示GIF
            lv_obj_t *gif = lv_gif_create(img_win);
            if (!gif) 
            {  // 检查GIF控件创建是否成功
                printf("错误：创建GIF控件失败\n");
                lv_obj_del(img_ui);
                return;
            }
            // 打印路径用于调试
            printf("加载GIF路径：%s\n", full_img_path);
            lv_gif_set_src(gif, full_img_path);  // 使用补全后的路径
            lv_obj_center(gif);//居中
        } 
        else if (strcmp(ext, ".jpg") == 0 || strcmp(ext, ".png") == 0) 
        {  // 显示静态图片（明确格式检查，避免其他类型文件错误）
            lv_obj_t *img = lv_img_create(img_win);
            if (!img) 
            {  // 检查图片控件创建是否成功
                printf("错误：创建图片控件失败\n");
                lv_obj_del(img_ui);
                return;
            }
            // 打印路径用于调试
            printf("加载图片路径：%s\n", full_img_path);
            lv_img_set_src(img, full_img_path);  // 使用补全后的路径
            lv_obj_center(img);//居中
        } 
        else 
        {  // 非图片格式处理
            printf("不支持的文件格式：%s\n", ext);
            lv_obj_t *tip_label = lv_label_create(img_win);
            lv_label_set_text(tip_label, "不支持的文件格式");
            lv_obj_center(tip_label);
        }
    } 
    else 
    {  // 无扩展名处理
        printf("文件无扩展名，无法识别类型\n");
        lv_obj_t *tip_label = lv_label_create(img_win);
        lv_label_set_text(tip_label, "未知文件类型");
        lv_obj_center(tip_label);
    }

    // 7. 加载图片界面，使其成为当前活动界面
    lv_scr_load(img_ui);
}


// 文件按钮退出事件
void close_btn_event_cb(lv_event_t *e)
{
    // 1. 获取文件信息和UI控制结构体
    FBI_P file_btn = (FBI_P)lv_event_get_user_data(e);
    if (file_btn == NULL || file_btn->UC_P == NULL || file_btn->UC_P->dir_ui_p == NULL) 
    {
        return;
    }
    struct Ui_Ctrl *UC_P = file_btn->UC_P;

    // 2. 恢复目录浏览界面（移除隐藏标志）
    lv_obj_clear_flag(UC_P->dir_ui_p->dir_ui, LV_OBJ_FLAG_HIDDEN);

    // 3. 销毁图片界面相关资源（从关闭按钮向上追溯父容器）
    lv_obj_t *close_btn = lv_event_get_target(e);
    lv_obj_t *img_win = lv_obj_get_parent(close_btn);      // 窗口
    lv_obj_t *img_ui = lv_obj_get_parent(img_win);         // 图片界面根容器
    if (img_ui != NULL) 
    {
        lv_obj_del(img_ui);  // 销毁根容器（连带所有子控件：窗口、按钮、图片）
    }

    // 4. 重新加载目录界面（确保显示在最上层）
    lv_scr_load(UC_P->dir_ui_p->dir_ui);
}















//第一个界面
START_UI_P Show_Start_Ui(struct Ui_Ctrl * UC_P)
{
    START_UI_P start_ui_p = (START_UI_P)malloc(sizeof(START_UI));
    if(start_ui_p == (START_UI_P)NULL)
    {
        perror("malloc start ui p ...");
        return NULL;
    }
    memset(start_ui_p,0,sizeof(START_UI));

    //创建第一个界面的 容器控件
    start_ui_p->start_ui = lv_obj_create((lv_obj_t *)NULL);
    
    //创建一个静态图片控件
    start_ui_p->beijing1 = lv_img_create(start_ui_p->start_ui);

    //设置图片控件的路径
    lv_img_set_src(start_ui_p->beijing1,"S:/555.jpg");

    //要在 当前活动屏幕 中 创建一个标签  显示LVGL--Linux Directory Browser    
    start_ui_p->tittle_lab = lv_label_create(start_ui_p->start_ui);                 //创建标签控件
    //lv_label_set_long_mode(start_ui_p->tittle_lab,LV_LABEL_LONG_SCROLL_CIRCULAR); //设置标签文本过长时的显示模式
    lv_obj_set_style_text_font(start_ui_p->tittle_lab,&my_kai_font_20,LV_STATE_DEFAULT);   //设置标签字体
    lv_label_set_text(start_ui_p->tittle_lab,"文件目录浏览器");                      //设置标签文本
    lv_obj_set_width(start_ui_p->tittle_lab,300);                                   //设置标签宽度
    lv_obj_set_pos(start_ui_p->tittle_lab,300,10);                                  //设置标签位置

    //初始进入按钮
    start_ui_p->annui = lv_btn_create(start_ui_p->start_ui);                       //创建按钮控件
    lv_obj_set_style_bg_opa(start_ui_p->annui,178,0);                              //设置按钮背景透明度
    lv_obj_set_style_bg_color(start_ui_p->annui, lv_color_hex(0xFF00FF), 0);       //设置按钮背景颜色
    lv_obj_set_size(start_ui_p->annui,80,80);                                      //设置按钮大小
    lv_obj_center(start_ui_p->annui);                                              //设置按钮居中

    //创建按钮标签类
    start_ui_p->tittle_lab0 = lv_label_create(start_ui_p->annui);                    //创建标签控件
    lv_obj_center(start_ui_p->tittle_lab0);                                          //设置标签居中
    lv_obj_set_style_text_font(start_ui_p->tittle_lab0,&my_kai_font_20,LV_STATE_DEFAULT); //设置标签字体
    lv_label_set_text(start_ui_p->tittle_lab0,"进入");                                //设置标签文本
    lv_obj_add_event_cb(start_ui_p->annui,Enter_Btn_Task,LV_EVENT_SHORT_CLICKED,UC_P);//为按钮添加中断事件

    //加载第一个界面
    lv_scr_load(start_ui_p->start_ui);

    //把第一个界面的结构体指针 存放给 界面控制结构体
    UC_P->start_ui_p = start_ui_p;

    return start_ui_p;
}



//第二个界面
DIR_UI_P Show_Dir_Ui(struct Ui_Ctrl * UC_P) 
{  
    DIR_UI_P dir_ui_p = (DIR_UI_P)malloc(sizeof(DIR_UI));
    if(dir_ui_p == NULL) {
        perror("malloc dir ui p ...");
        return NULL;
    }
    memset(dir_ui_p,0,sizeof(DIR_UI));


    // 关键：先将当前创建的dir_ui_p赋值给UC_P->dir_ui_p，确保Show_Dir_List能访问到
    UC_P->dir_ui_p = dir_ui_p;

    // 创建界面容器
    dir_ui_p->dir_ui = lv_obj_create(NULL);




    // 先创建背景图片（父对象是界面容器）
    dir_ui_p->beijing2 = lv_img_create(dir_ui_p->dir_ui);
    lv_img_set_src(dir_ui_p->beijing2, "S:/555.jpg");  // LVGL 8.2 支持直接传路径
    // 设置透明度（LV_OPA_200 需在 lv_conf.h 中定义，或直接用 200）
    lv_obj_set_style_opa(dir_ui_p->beijing2, 178, 0);
    




    // 创建目录列表（后创建，层级高于背景图）
    dir_ui_p->dir_list = lv_list_create(dir_ui_p->dir_ui);
    lv_obj_set_size(dir_ui_p->dir_list, 200, 460);
    lv_obj_set_pos(dir_ui_p->dir_list, 10, 10);
    // 目录列表背景半透明
    lv_obj_set_style_bg_opa(dir_ui_p->dir_list, LV_OPA_50, 0);
    lv_obj_set_style_bg_color(dir_ui_p->dir_list, lv_color_hex(0xFFFFFF), 0);

    // 关键1：清除列表控件的内边距（避免列表项与列表边缘有间隙）
    lv_obj_set_style_pad_all(dir_ui_p->dir_list, 0, 0);  // 四周内边距设为0
    lv_obj_set_style_pad_left(dir_ui_p->dir_list, 0, 0);  // 左内边距单独设置（保险）
    lv_obj_set_style_pad_right(dir_ui_p->dir_list, 0, 0); // 右内边距单独设置（保险）

    








    // 创建文件容器
    dir_ui_p->file_ui = lv_obj_create(dir_ui_p->dir_ui);
    lv_obj_set_size(dir_ui_p->file_ui, 570, 410);
    lv_obj_set_pos(dir_ui_p->file_ui, 220, 60);
    lv_obj_set_scrollbar_mode(dir_ui_p->file_ui, LV_SCROLLBAR_MODE_AUTO);// 允许自动显示滚动条
    lv_obj_set_scroll_dir(dir_ui_p->file_ui, LV_DIR_VER); // 允许垂直滚动
    // 文件容器背景半透明
    lv_obj_set_style_bg_opa(dir_ui_p->file_ui, LV_OPA_50, 0);
    lv_obj_set_style_bg_color(dir_ui_p->file_ui, lv_color_hex(0xFFFFFF), 0);

    // 文件布局设置
    lv_obj_set_flex_flow(UC_P->dir_ui_p->file_ui, LV_FLEX_FLOW_ROW_WRAP);// 水平方向排列，自动换行
    lv_obj_set_flex_align(
        UC_P->dir_ui_p->file_ui,
        LV_FLEX_ALIGN_START,    // 水平方向左对齐
        LV_FLEX_ALIGN_START,    // 垂直方向上对齐
        LV_FLEX_ALIGN_CENTER    // 垂直方向居中对齐
    );
    lv_obj_set_style_pad_row(UC_P->dir_ui_p->file_ui, 20, 0);    // 上下间距
    lv_obj_set_style_pad_right(UC_P->dir_ui_p->file_ui, 20, 0);  // 列间距的右对齐
    lv_obj_set_style_pad_left(UC_P->dir_ui_p->file_ui, 20, 0);   // 列间距的左对齐
    // 新增：清除顶部内边距，确保内容从容器顶端开始
    lv_obj_set_style_pad_top(UC_P->dir_ui_p->file_ui, 0, 0);
    

    
    







    //创建文件路径控件
    dir_ui_p->file_ui_lu = lv_btn_create(dir_ui_p->dir_ui);
    lv_obj_set_size(dir_ui_p->file_ui_lu, 375, 40);
    lv_obj_set_pos(dir_ui_p->file_ui_lu, 220, 10);
    // 文件路径控件背景半透明
    lv_obj_set_style_bg_opa(dir_ui_p->file_ui_lu, LV_OPA_50, 0);
    lv_obj_set_style_bg_color(dir_ui_p->file_ui_lu, lv_color_hex(0xFFFFFF), 0);
    // 初始化路径标签（新增代码）
    dir_ui_p->path_label = lv_label_create(dir_ui_p->file_ui_lu);       // 父控件为file_ui_lu
    lv_obj_set_pos(dir_ui_p->path_label, 2, 2);                         // 标签在file_ui_lu内的位置
    lv_obj_set_width(dir_ui_p->path_label, 365);                        // 标签宽度（略小于file_ui_lu，留边距）
    lv_obj_set_style_text_color(dir_ui_p->path_label, lv_color_hex(0x000000), 0);// 设置标签颜色
    lv_label_set_long_mode(dir_ui_p->path_label, LV_LABEL_LONG_SCROLL_CIRCULAR); // 长路径滚动显示
    lv_label_set_text(dir_ui_p->path_label, DEFAULT_SHOW_DIR);          // 初始显示默认路径（/）
    //标签文本：在 Dir_Btn_Task1 中更新
    
    
    




    // 显示目录列表（此时UC_P->dir_ui_p已指向当前dir_ui_p，可正常访问dir_list）
    if(Show_Dir_List(DEFAULT_SHOW_DIR, UC_P) == false) 
    {
        perror("show dir list failed");
        // 失败时释放资源，避免内存泄漏
        lv_obj_del(dir_ui_p->dir_ui);
        free(dir_ui_p);
        UC_P->dir_ui_p = NULL; // 重置为空
        UC_P->start_ui_p = Show_Start_Ui(UC_P); // 回退到第一个界面
        return NULL; // 返回NULL（正确的指针类型）
    }







    // 创建返回按钮（后创建，层级高于背景图）
    dir_ui_p->annui1 = lv_btn_create(dir_ui_p->dir_ui);
    lv_obj_set_size(dir_ui_p->annui1, 90, 40);                                          // 设置按钮大小
    lv_obj_set_pos(dir_ui_p->annui1, 605, 10);                                          // 设置按钮位置
    lv_obj_set_style_bg_opa(dir_ui_p->annui1, LV_OPA_50, 0);                            // 设置按钮透明度
    lv_obj_set_style_bg_color(dir_ui_p->annui1, lv_color_hex(0x00FF80), 0);             // 设置按钮背景颜色
    lv_obj_add_event_cb(dir_ui_p->annui1,Dir_Btn_Task,LV_EVENT_SHORT_CLICKED,UC_P);     // 给按钮注册中断事件
    dir_ui_p->tittle_lab1 = lv_label_create(dir_ui_p->annui1);                          //创建按钮标签基于返回按钮为父类
    lv_obj_center(dir_ui_p->tittle_lab1);                                               //设置标签基于按钮居中
    lv_obj_set_style_text_font(dir_ui_p->tittle_lab1,&my_kai_font_20,LV_STATE_DEFAULT); //设置标签字体
    lv_label_set_text(dir_ui_p->tittle_lab1,"返回");                                    //设置按钮标签的文本 
    lv_obj_set_style_text_color(dir_ui_p->tittle_lab1, lv_color_hex(0xFF0000), 0);      // 设置标签颜色




    // 创建退出按钮（后创建，层级高于背景图）
    dir_ui_p->annui2 = lv_btn_create(dir_ui_p->dir_ui);
    lv_obj_set_size(dir_ui_p->annui2, 90, 40);                                      // 设置按钮大小
    lv_obj_set_pos(dir_ui_p->annui2, 700, 10);                                      // 设置按钮位置
    lv_obj_set_style_bg_opa(dir_ui_p->annui2, LV_OPA_50, 0);                        // 设置按钮透明度
    lv_obj_set_style_bg_color(dir_ui_p->annui2, lv_color_hex(0xFF0000), 0);         // 设置按钮背景颜色
    lv_obj_add_event_cb(dir_ui_p->annui2,Exit_Btn_Task,LV_EVENT_SHORT_CLICKED,UC_P);// 给按钮注册中断事件
    dir_ui_p->tittle_lab2 = lv_label_create(dir_ui_p->annui2);                      //创建按钮标签基于进入按钮为父类
    lv_obj_center(dir_ui_p->tittle_lab2);                                           // 设置标签基于按钮居中
    lv_obj_set_style_text_font(dir_ui_p->tittle_lab2,&my_kai_font_20,LV_STATE_DEFAULT); // 设置标签字体
    lv_label_set_text(dir_ui_p->tittle_lab2,"退出");                                // 设置按钮标签的文本
    lv_obj_set_style_text_color(dir_ui_p->tittle_lab2, lv_color_hex(0x00CC00), 0);  // 设置标签颜色

    // 加载界面容器
    lv_scr_load(dir_ui_p->dir_ui);

    return dir_ui_p;
}


// 第三个界面实现
END_UI_P Show_End_Ui(struct Ui_Ctrl *UC_P) 
{
    END_UI_P end_ui_p = (END_UI_P)malloc(sizeof(END_UI));
    if(end_ui_p == NULL) {
        perror("malloc end ui failed");
        return NULL;
    }
    memset(end_ui_p, 0, sizeof(END_UI));

    // 创建界面容器
    end_ui_p->end_ui = lv_obj_create(NULL);
    lv_obj_set_size(end_ui_p->end_ui, 800, 480);

    // 背景图片
    end_ui_p->beijing3 = lv_img_create(end_ui_p->end_ui);
    lv_img_set_src(end_ui_p->beijing3, "S:/222.jpg"); // 复用背景图
    //lv_obj_set_style_opa(end_ui_p->beijing3, 178, 0); // 半透明


    // 标题标签
    end_ui_p->tittle_lab4 = lv_label_create(end_ui_p->end_ui);                      //创建标签
    lv_label_set_text(end_ui_p->tittle_lab4, "1234567890");                         //设置标签文本
    lv_obj_set_pos(end_ui_p->tittle_lab4, 350, 240);                                //设置标签位置
    lv_obj_set_style_text_color(end_ui_p->tittle_lab4, lv_color_hex(0xFFFFFF), 0);  //设置标签颜色


    // 创建返回按钮
    end_ui_p->annui3 = lv_btn_create(end_ui_p->end_ui);                             // 创建按钮      
    lv_obj_set_size(end_ui_p->annui3, 90, 40);                                      // 设置按钮大小
    lv_obj_set_pos(end_ui_p->annui3, 605, 10);                                      // 设置按钮位置
    lv_obj_set_style_bg_opa(end_ui_p->annui3, LV_OPA_50, 0);                        // 设置按钮透明度
    lv_obj_set_style_bg_color(end_ui_p->annui3, lv_color_hex(0x00FF80), 0);         // 设置按钮背景颜色
    lv_obj_add_event_cb(end_ui_p->annui3, Back_Btn_Task, LV_EVENT_SHORT_CLICKED, UC_P);// 给按钮注册中断事件
    end_ui_p->tittle_lab3 = lv_label_create(end_ui_p->annui3);                      //创建按钮标签基于返回按钮为父类
    lv_obj_center(end_ui_p->tittle_lab3);                                           // 设置标签基于按钮居中
    lv_obj_set_style_text_font(end_ui_p->tittle_lab3,&my_kai_font_20,LV_STATE_DEFAULT); // 设置标签字体
    lv_label_set_text(end_ui_p->tittle_lab3, "返回");                                // 设置按钮标签的文本
    lv_obj_set_style_text_color(end_ui_p->tittle_lab3, lv_color_hex(0xFF0000), 0);  // 设置标签颜色


    // 创建退出按钮
    end_ui_p->annui4 = lv_btn_create(end_ui_p->end_ui);                             // 创建按钮
    lv_obj_set_size(end_ui_p->annui4, 90, 40);                                      // 设置按钮大小
    lv_obj_set_pos(end_ui_p->annui4, 700, 10);                                      // 设置按钮位置
    lv_obj_set_style_bg_opa(end_ui_p->annui4, LV_OPA_50, 0);                        // 设置按钮透明度
    lv_obj_set_style_bg_color(end_ui_p->annui4, lv_color_hex(0xFF0000), 0);         // 设置按钮背景颜色
    lv_obj_add_event_cb(end_ui_p->annui4,Exit_Btn_tuichu, LV_EVENT_SHORT_CLICKED, UC_P);// 给按钮注册中断事件
    end_ui_p->tittle_lab5 = lv_label_create(end_ui_p->annui4);                      //创建按钮标签基于进入按钮为父类
    lv_obj_center(end_ui_p->tittle_lab5);                                           // 设置标签基于按钮居中
    lv_obj_set_style_text_font(end_ui_p->tittle_lab5,&my_kai_font_20,LV_STATE_DEFAULT); // 设置标签字体
    lv_label_set_text(end_ui_p->tittle_lab5, "退出");                                // 设置按钮标签的文本
    lv_obj_set_style_text_color(end_ui_p->tittle_lab5, lv_color_hex(0x00CC00), 0);  // 设置标签颜色

    // 加载界面
    lv_scr_load(end_ui_p->end_ui);
    return end_ui_p;
}




























//显示指定目录下的文件夹，第一次默认显示根目录
//显示普通文件大图标
bool Show_Dir_List(const char * obj_dir_path, struct Ui_Ctrl * UC_P) 
{
    DIR * dp = opendir(obj_dir_path);
    if(dp == NULL) 
    {
        perror("opendir failed");
        return false;
    }

    // 列表项样式（保持不变）
    static lv_style_t list_item_style;
    lv_style_init(&list_item_style);
    lv_style_set_min_width(&list_item_style, 200);
    lv_style_set_height(&list_item_style, 50);
    lv_style_set_pad_left(&list_item_style, 10);
    lv_style_set_pad_right(&list_item_style, 10);

    lv_obj_clean(UC_P->dir_ui_p->file_ui); // 清除文件容器内所有子对象（旧文件项）


    struct dirent * eq;
    while((eq = readdir(dp)) != NULL) 
    {
        if(strcmp(eq->d_name, ".") == 0 )
        {
            continue; // 忽略当前目录
        }

        if(eq->d_type == DT_DIR) // 只处理文件夹
        {   
           // 用Create_Node创建链表函数 创建节点（替代malloc）
            DBI_P btn_inf = Create_Node();
            if(btn_inf == (DBI_P)-1) 
            {
                perror("创建节点失败");
                continue;
            }
            btn_inf->UC_P = UC_P;



            // 拼接新目录路径（处理末尾是否带'/'）
            if(strcmp(eq->d_name,"..") == 0)  
            {
                char * addr = strrchr(obj_dir_path,'/');//获取最后一个/的地址
                
                //如果最后一个/ 是第一个位置那么就是二级目录
                if(strcmp(obj_dir_path,"/") == 0 ||  addr == &obj_dir_path[0])
                {
                    strcpy(btn_inf->new_dir_name,DEFAULT_SHOW_DIR);
                }
                else
                {
                    // 正常情况：将当前路径复制到新目录名变量
                    strcpy(btn_inf->new_dir_name,obj_dir_path);
                    // 再次查找最后一个'/'（因为使用了复制后的字符串，更安全）
                    char * new_addr = strrchr(btn_inf->new_dir_name,'/');
                    // 将最后一个'/'替换为字符串结束符'\0'，相当于截断掉最后一级目录
                    // 例如"/home/user/doc" → 截断后变为"/home/user"
                    *new_addr = '\0';
                }
            }
            else//不按..正常拼接
            {
                //如果obj_dir_path末尾有'/'，直接拼接
                if(obj_dir_path[strlen(obj_dir_path)-1] == '/')
                {
                    sprintf(btn_inf->new_dir_name,"%s%s",obj_dir_path,eq->d_name);
                }
                else
                {
                    sprintf(btn_inf->new_dir_name,"%s/%s",obj_dir_path,eq->d_name);
                }
            }

            //确保链表节点正确加入链表
            if(!Head_Add_Node(UC_P->dir_btn_list_head, btn_inf)) 
            {
                perror("添加目录节点失败");
                free(btn_inf);  // 失败时释放已创建的节点，避免内存泄漏
                continue;       // 继续处理下一个目录项
            }

            // 添加目录按钮到列表
            lv_obj_t *dir_btn = lv_list_add_btn(UC_P->dir_ui_p->dir_list, LV_SYMBOL_DIRECTORY, eq->d_name);
            // 设置按钮样式
            lv_obj_add_style(dir_btn, &list_item_style, 0); 
            // 注册点击事件，传递路径信息
            lv_obj_add_event_cb(dir_btn, Dir_Btn_Task1, LV_EVENT_SHORT_CLICKED, btn_inf);
        }
        else if(eq->d_type == DT_REG) // 处理普通文件
        {
            // 拼接文件完整路径
            char full_path[512];
            if(obj_dir_path[strlen(obj_dir_path)-1] == '/')
            {
                sprintf(full_path, "S:%s%s", obj_dir_path, eq->d_name);
            }
            else
            {
                sprintf(full_path, "S:%s/%s", obj_dir_path, eq->d_name);
            }

            // 创建文件方块项（调用原有Create_File_Square_Item）
            FBI_P file_item = Create_File_Square_Item(eq->d_name, full_path, UC_P);
            if(file_item == NULL)
            {
                printf("创建文件项失败: %s\n", eq->d_name);
                continue;
            }
        }

    }

    if(closedir(dp) == -1)  
    {
        perror("closedir failed");
        return false;
    }

    lv_obj_scroll_to_y(UC_P->dir_ui_p->file_ui, 0, LV_ANIM_OFF); // 滚动到顶部
    return true;
}




















//目录循环显示
void Dir_Btn_Task1(lv_event_t * e) 
{
    // 获取按钮关联的目录信息
    DBI_P btn_inf = (DBI_P)e->user_data;
    if (!btn_inf) 
    {
        printf("目录数据无效\n");
        return;
    }


    // 备份路径和界面指针
    char new_dir[512];
    //复制当前目录路径
    strcpy(new_dir, btn_inf->new_dir_name);
    // 获取UI控制结构体指针
    struct Ui_Ctrl * UC_P = btn_inf->UC_P;

    // 用链表销毁函数  释放所有节点（保留头节点）
    if(!Destory_Dir_Btn_List(UC_P->dir_btn_list_head))
    {
        printf("销毁链表失败\n");
        return;
    }

    //销毁文件链表
    if(!Destory_File_Btn_List(&UC_P->file_btn_list_head)) // 传地址
    { 
        printf("销毁文件链表失败\n");
        return;
    }



    // 清理旧列表并加载新目录
    lv_obj_clean(UC_P->dir_ui_p->dir_list);
    Show_Dir_List(new_dir, UC_P);

    // 更新路径标签
    lv_label_set_text(UC_P->dir_ui_p->path_label, new_dir);
}


// 创建链表节点（双向循环链表，初始指向自身）
DBI_P Create_Node()
{
    DBI_P new_node = (DBI_P)malloc(sizeof(DBI));
    if(new_node == NULL)
    {
        perror("创建节点失败");
        return (DBI_P)-1; // 用-1表示创建失败
    }
    memset(new_node, 0, sizeof(DBI));

    new_node->next = new_node; // 初始自循环
    new_node->prev = new_node;

    return new_node;
}

// 头插法添加节点到链表
bool Head_Add_Node(DBI_P head_node, DBI_P new_node)
{
    if(head_node == NULL || new_node == NULL)
    {
        printf("头节点或新节点无效\n");
        return false;
    }

    // 插入到头部后面
    new_node->next = head_node->next;
    head_node->next->prev = new_node;
    new_node->prev = head_node;
    head_node->next = new_node;

    return true;
}

// 销毁链表（仅保留头节点）
bool Destory_Dir_Btn_List(DBI_P head_node)
{
    if(head_node == NULL)
    {
        printf("invalid head node\n");
        return false;
    }
    // 遍历并释放所有节点（除头节点外）
    while(head_node->next != head_node)
    {
        // 获取下一个节点
        DBI_P free_node = head_node->next;
        // 断开节点连接
        free_node->next->prev = free_node->prev;
        free_node->prev->next = free_node->next;
        // 释放节点
        free(free_node);
    }
    return true;
}




























// 创建文件方块项（大图标方块样式）
static FBI_P Create_File_Square_Item(const char *file_name, const char *full_path, struct Ui_Ctrl *UC_P) 
{
    // 1. 分配文件项内存（与目录项逻辑一致）
    FBI_P file_btn = (FBI_P)malloc(sizeof(FILE_BTN_INFO));
    if(file_btn == NULL) 
    {
        perror("malloc file btn failed");
        return NULL;
    }
    memset(file_btn, 0, sizeof(FILE_BTN_INFO));

    // 2. 保存文件信息（与目录项数据结构一致）
    strncpy(file_btn->file_name, file_name, 255);
    strncpy(file_btn->full_path, full_path, 511);
    file_btn->UC_P = UC_P;

    // 3.使用头插法函数添加到文件链表
    if(!File_Head_Add_Node(&UC_P->file_btn_list_head, file_btn))
    {
        printf("文件节点添加失败\n");
        free(file_btn);
        return NULL;
    }

    // 检查父控件是否有效
    if(UC_P == NULL || UC_P->dir_ui_p == NULL || UC_P->dir_ui_p->file_ui == NULL) {
        printf("文件列表父控件无效\n");
        free(file_btn);
        return NULL;
    }


    // 4. 创建方块容器（按钮）
    lv_obj_t *square_container = lv_btn_create(UC_P->dir_ui_p->file_ui);
    lv_obj_set_size(square_container, 90,90); // 方块大小

    // 基础样式设置
    lv_obj_set_style_radius(square_container, 8, LV_STATE_DEFAULT); // 8是圆角半径
    lv_obj_set_style_bg_color(square_container, lv_color_hex(0xF0F0F0), LV_STATE_DEFAULT);// 默认颜色
    lv_obj_set_style_bg_color(square_container, lv_color_hex(0xFF99FF), LV_STATE_PRESSED);// 按下颜色

    


    // 5. 在方块中添加文件图标（保留原有LVGL文件图标）
    lv_obj_t *file_icon = lv_label_create(square_container);  
    char *ext = strrchr(file_name, '.'); // 获取文件扩展名
    if (ext != NULL) 
    {
        // 判断是否为图片格式
        if (strcmp(ext, ".jpg") == 0 || strcmp(ext, ".jpeg") == 0 ||
            strcmp(ext, ".png") == 0 || (strcmp(ext, ".bmp") == 0))
        {
            lv_label_set_text(file_icon, LV_SYMBOL_IMAGE); // 图片专用图标
        } else if (strcmp(ext, ".gif") == 0) 
        {
            lv_label_set_text(file_icon, LV_SYMBOL_REFRESH); // GIF可用刷新图标
        } else 
        {
            lv_label_set_text(file_icon, LV_SYMBOL_FILE); // 其他文件用默认图标
        }
    } 
    else 
    {
        lv_label_set_text(file_icon, LV_SYMBOL_FILE); // 无扩展名用默认图标
    }
    //lv_obj_set_style_text_font(file_icon, &lv_font_montserrat_28, 0); // 放大图标
    lv_obj_set_style_text_color(file_icon, lv_color_hex(0x3366FF), 0);  // 图标颜色
    lv_obj_align(file_icon, LV_ALIGN_TOP_MID, 0, 15);                   // 图标对齐方式


    // 6. 在方块中添加文件名标签（图标下方）
    lv_obj_t *name_label = lv_label_create(square_container);           // 文件名标签
    lv_label_set_text(name_label, file_name);                           // 文件名
    lv_obj_set_width(name_label, 100);                                  // 文字宽度
    lv_label_set_long_mode(name_label, LV_LABEL_LONG_WRAP);             // 文字换行
    lv_obj_align(name_label, LV_ALIGN_BOTTOM_MID, 0, 0);                // 标签对于按钮对齐
    lv_obj_set_style_text_align(name_label, LV_TEXT_ALIGN_CENTER, 0);   // 文字对于标签对齐
    lv_obj_set_style_text_color(name_label, lv_color_hex(0x000000), 0); // 文字颜色
    lv_obj_set_style_text_font(name_label, &lv_font_montserrat_14, 0);  // 适配的字体大小
    // 固定文件名标签高度，避免换行导致整体高度变化
    //lv_obj_set_height(name_label, 40);  // 预留2行文字高度


    // 7. 为所有方块绑定事件(全局绑定)
    lv_obj_add_event_cb(
        square_container,  // 按钮对象（方块容器）
        File_Btn_Task,     // 回调函数（进入图片界面）
        LV_EVENT_SHORT_CLICKED,  // 短按事件
        file_btn           // 传递文件信息（含路径和UI控制结构体）
    );



    return file_btn;
}






// 文件链表销毁函数（释放所有文件节点）
bool Destory_File_Btn_List(FBI_P *head)
{
    if(head == NULL) return false; // 检查传入的指针是否有效
    FBI_P current = *head;         // 从头部开始遍历
    while(current != NULL)
    {
        FBI_P next_node = current->next;  // 先保存下一个节点
        free(current);                    // 释放当前节点
        current = next_node;              // 使用保存的下一个节点继续遍历
    }
    *head = NULL; // 将外部头指针置空（关键：避免野指针）
    return true;
}

// 文件链表头插法添加节点
bool File_Head_Add_Node(FBI_P *head, FBI_P new_node)
{
    if(new_node == NULL || head == NULL)
    {
        printf("新节点无效\n");
        return false;
    }
    new_node->next = *head; // 新节点指向原头节点
    *head = new_node;       // 头指针指向新节点
    return true;
}