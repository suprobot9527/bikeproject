#include "ui.h"

char time_buf[9];
char prev_time_buf[9];
// 电量
lv_obj_t *power_label;
// 观察者初始化
void ui_subject_init(void)
{
    // 卫星数量
    lv_subject_init_int(&satesubject, 0);
    // 骑行速度
    lv_subject_init_float(&speedsubject, 0.0);
    // 骑行里程
    lv_subject_init_float(&distancesubject, 0.0);
    // 坡度
    lv_subject_init_float(&slopesubject, 0.0);
    // 经度
    lv_subject_init_float(&longsubject, 113.835463);
    // 纬度
    lv_subject_init_float(&latsubject, 22.628734);
    // 骑行时间,第二个参数为字符串缓冲区，第三个参数为上一个字符串缓冲区，第四个参数为缓冲区大小，第五个参数为初始值
    lv_subject_init_string(&timesubject, time_buf, prev_time_buf, sizeof(time_buf), "00 : 00");
    // 缩放等级
    lv_subject_init_int(&zoomsubject, 14);
    // 样式
    lv_subject_init_int(&stylesubject, 0);
}

// 样式初始化
void ui_style_init(void)
{
    // 黑色样式
    lv_style_init(&darkstyle);
    lv_style_set_bg_color(&darkstyle, lv_color_black());
    lv_style_set_text_color(&darkstyle, lv_color_white());
    lv_style_set_pad_all(&darkstyle, 0);
    lv_style_set_radius(&darkstyle, 0);
    lv_style_set_border_width(&darkstyle, 0);
    // 白色样式
    lv_style_init(&whitestyle);
    lv_style_set_bg_color(&whitestyle, lv_color_white());
    lv_style_set_text_color(&whitestyle, lv_color_black());
    lv_style_set_pad_all(&whitestyle, 0);
    lv_style_set_radius(&whitestyle, 0);
    lv_style_set_border_width(&whitestyle, 0);
    // 灰色样式
    lv_style_init(&graystyle);
    lv_style_set_bg_color(&graystyle, lv_palette_main(LV_PALETTE_GREY));
    lv_style_set_text_color(&graystyle, lv_color_black());
    lv_style_set_pad_all(&graystyle, 0);
    lv_style_set_radius(&graystyle, 0);
    lv_style_set_border_width(&graystyle, 0);
}

// 创建标题
void ui_create_title(lv_obj_t *parent)
{
    lv_obj_t *title = lv_obj_create(parent);
    lv_obj_set_width(title, lv_pct(100));
    // 设置标题组件大小,使用网格纵向排列
    lv_obj_set_flex_grow(title, 1);
    // 设置背景颜色
    // lv_obj_set_style_bg_color(title, lv_palette_main(LV_PALETTE_BLUE), 0);
    // 卫星个数
    lv_obj_t *sat_label = lv_label_create(title);
    lv_label_bind_text(sat_label, &satesubject, LV_SYMBOL_GPS " %d");
    // 左对齐
    lv_obj_align(sat_label, LV_ALIGN_LEFT_MID, 8, 0);
    // 是否运动
    lv_obj_t *speed_label = lv_label_create(title);
    // lv_label_set_text(speed_label, "stopped");
    ui_common_bindlanguage(speed_label, tags[0]);
    // 居中
    lv_obj_align(speed_label, LV_ALIGN_CENTER, 0, 0);
    // 电量
    power_label = lv_label_create(title);
    lv_label_set_text(power_label, LV_SYMBOL_BATTERY_FULL);
    // 右对齐
    lv_obj_align(power_label, LV_ALIGN_RIGHT_MID, -8, 0);
}
// 创建内容
void ui_create_content(lv_obj_t *parent)
{
    lv_obj_t *content = lv_obj_create(parent);
    lv_obj_set_width(content, lv_pct(100));
    ui_common_binstyle(content, &whitestyle);

    // 设置内容组件大小,使用网格纵向排列
    lv_obj_set_flex_grow(content, 11);
    // 设置背景颜色
    // lv_obj_set_style_bg_color(content, lv_palette_main(LV_PALETTE_RED), 0);
    // 设置标签视图页面切换
    lv_obj_t *tabview = lv_tabview_create(content);
    lv_tabview_set_tab_bar_position(tabview, LV_DIR_BOTTOM);
    lv_obj_t *tab_bar = lv_tabview_get_tab_bar(tabview);
    lv_obj_set_height(tab_bar, 25); // 设置标签栏高度为 50 像素
    // lv_obj_t *tv_content = lv_tabview_get_content(tabview);
    // ui_common_binstyle(tv_content, &whitestyle);   // 绑定主题
    lv_obj_t *roadmap = lv_tabview_add_tab(tabview, "roadmap");
    lv_obj_t *general = lv_tabview_add_tab(tabview, "general");
    lv_obj_t *setting = lv_tabview_add_tab(tabview, "setting");
    // 获取标签
    lv_obj_t *bar = lv_tabview_get_tab_bar(tabview);
    // 取消选项卡的滚动事件
    lv_obj_remove_flag(lv_tabview_get_content(tabview), LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *roadmaplabel = lv_obj_get_child(lv_obj_get_child(bar, 0), 0);
    lv_obj_t *generallabel = lv_obj_get_child(lv_obj_get_child(bar, 1), 0);
    lv_obj_t *settinglabel = lv_obj_get_child(lv_obj_get_child(bar, 2), 0);
    ui_common_bindlanguage(roadmaplabel, tags[2]);
    ui_common_bindlanguage(generallabel, tags[3]);
    ui_common_bindlanguage(settinglabel, tags[4]);

    // 透明度
    lv_obj_set_style_bg_opa(roadmap, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_opa(general, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_opa(setting, LV_OPA_COVER, 0);
    // 设置按键尺寸

    // 设置背景色
    //  lv_obj_set_style_bg_color(roadmap, lv_palette_main(LV_PALETTE_GREEN), 0);
    //  lv_obj_set_style_bg_color(general, lv_palette_main(LV_PALETTE_YELLOW), 0);
    //  lv_obj_set_style_bg_color(setting, lv_palette_main(LV_PALETTE_BLUE), 0);

    // 加载设置页面
    ui_setting_create(setting);
    // 创建数据显示页面
    ui_general_create(general);
    // 创建路书
    ui_roadmap_create(roadmap);
}
// 画页面
void ui_drawPage(void)
{
    // 创建界面
    lv_obj_t *scr = lv_scr_act();
    // 创建页面容器
    lv_obj_t *div = lv_obj_create(scr);
    lv_obj_set_size(div, lv_pct(100), lv_pct(100));

    // 设置页面容器的样式
    ui_common_binstyle(div, &whitestyle);
    lv_subject_init_int(&stylesubject, 0);
    // 网格布局
    lv_obj_set_layout(div, LV_LAYOUT_FLEX);
    // 设置纵向排列
    lv_obj_set_flex_flow(div, LV_FLEX_FLOW_COLUMN);
    // 去除格子的间隙
    lv_obj_set_style_pad_row(div, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_column(div, 0, LV_PART_MAIN);
    // 创建标题
    ui_create_title(div);
    // 创建内容
    ui_create_content(div);
}
void ui_create(void)
{
    // 观察者初始化
    ui_subject_init();
    // 样式初始化
    ui_style_init();
    // 添加翻译
    lv_translation_add_static(languages, tags, translations);
    // 默认语言
    lv_translation_set_language(languages[0]);
    // 创建界面
    ui_drawPage();
}

//根据电压调节电量图标  
void ui_update_power(float voltage,bool is_charging)
{
    if (is_charging)
    {
        //正在充电，显示充电图标
        lv_label_set_text(power_label,LV_SYMBOL_CHARGE);
    }else{
        //根据电压调节电量图标
        if (voltage >= 4.0f)
        {
            lv_label_set_text(power_label, LV_SYMBOL_BATTERY_FULL);
        }
        else if (voltage >= 3.7f)
        {
            lv_label_set_text(power_label, LV_SYMBOL_BATTERY_3);
        }
        else if (voltage >= 3.4f)
        {
            lv_label_set_text(power_label, LV_SYMBOL_BATTERY_2);
        }
        else if (voltage >= 3.0f)
        {
            lv_label_set_text(power_label, LV_SYMBOL_BATTERY_1);
        }
        else
        {
            lv_label_set_text(power_label, LV_SYMBOL_BATTERY_EMPTY);
        }
    }
    
}

