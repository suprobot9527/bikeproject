#include "ui_roadmap.h"

#define TILE_SIZE 256

// 九宫格容器缓冲
lv_obj_t *images[9];
// 地图路径
char map_paths[256];
// 九宫格地图容器
static lv_obj_t *tile_grid_map = NULL;
static lv_obj_t *g_map_view = NULL;
// 回到原点时避免触发滑块回调重入
static bool g_recentering = false;
// 记录滚动后的坐标
int32_t last_scroll_x = 0, last_scroll_y = 0;

// 中心点到屏幕的距离
int sw_x = 0, sw_y = 0;
bool need_update = false;
// 旧缩放等级
uint8_t old_zoom = 0;
// 地图原点对象
lv_obj_t *origin;
// 地图相关结构体
typedef struct
{
    // 用户所在位置
    int world_x; // 用户相对于世界的x角标
    int world_y; // 用户相对于世界的y角标
    int map_x;   // 用户相对于地图的x角标
    int map_y;   // 用户相对于地图的y角标
    int rela_x;  // 用户相对于中心点的x坐标
    int rela_y;  // 用户相对于中心点的y坐标
    // 屏幕所在位置
    int center_world_x; // 经度计算出来屏幕中心世界地图x像素点
    int center_world_y; // 纬度计算出来屏幕中心世界地图y像素点
    int center_map_x;   // 除计算出来的屏幕中心世界地图x图片坐标
    int center_map_y;   // 除计算出来的屏幕中心世界地图y图片坐标
    int center_rela_x;  // 模运算出来的屏幕中心相对于图片边界的x像素点
    int center_rela_y;  // 模运算出来的屏幕中心相对于图片边界的y像素点

} map_view_t;
map_view_t tilemap;
// 计算地图函数
void calculate_map(lv_obj_t *parent, lv_obj_t *map)
{
    int zoom = lv_subject_get_int(&zoomsubject);
    int max_tile = (1 << zoom) - 1;

    // 加载九宫格地图
    for (int i = 0; i < 9; i++)
    {
        if (images[i] == NULL)
        {
            images[i] = lv_image_create(map);

            // 添加到网格
            lv_obj_set_grid_cell(images[i], LV_GRID_ALIGN_STRETCH, i % 3, 1, LV_GRID_ALIGN_STRETCH, i / 3, 1);
        }

        int tile_x = tilemap.center_map_x + (i % 3) - 1;
        int tile_y = tilemap.center_map_y + (i / 3) - 1;

        if (tile_x < 0)
            tile_x = 0;
        if (tile_y < 0)
            tile_y = 0;
        if (tile_x > max_tile)
            tile_x = max_tile;
        if (tile_y > max_tile)
            tile_y = max_tile;

        sprintf(map_paths, "S:/%d/%d/%d/tile.bmp", zoom, tile_x, tile_y);
        lv_image_set_src(images[i], map_paths);
    }

    // 计算偏移
    int32_t scroll_x = TILE_SIZE + (tilemap.center_rela_x - sw_x / 2);
    int32_t scroll_y = TILE_SIZE + (tilemap.center_rela_y - sw_y / 2);
    // printf("sw_x: %d, sw_y: %d\n", sw_x, sw_y);
    // printf("rela_x: %d, rela_y: %d\n", tilemap.center_rela_x, tilemap.center_rela_y);
    // printf("scroll_x: %d, scroll_y: %d\n", scroll_x, scroll_y);

    // 设置偏移
    need_update = true;
    lv_obj_scroll_to(parent, scroll_x, scroll_y, LV_ANIM_OFF);
    need_update = false;
    last_scroll_x = scroll_x;
    last_scroll_y = scroll_y;

    // 设置原点位置
    if (origin != NULL)
    {
        //获取九宫格起始点坐标
        int start_x = tilemap.center_world_x-tilemap.center_rela_x-TILE_SIZE;
        int start_y = tilemap.center_world_y-tilemap.center_rela_y-TILE_SIZE;
        lv_obj_add_flag(origin, LV_OBJ_FLAG_IGNORE_LAYOUT);
        lv_obj_add_flag(origin, LV_OBJ_FLAG_FLOATING);
        lv_obj_move_foreground(origin);
       lv_obj_set_pos(origin,tilemap.world_x - start_x - 10, tilemap.world_y - start_y - 10);
    }
}

// 滚动结束事件回调
static void ui_roadmap_scroll_end_event_handler(lv_event_t *e)
{
    if (need_update)
    {
        // 如果正在更新地图，则不处理滚动事件
        return;
    }
    // 获取滚动对象
    lv_obj_t *obj = lv_event_get_target(e);
    // 获取当前滚动坐标
    int32_t scroll_x = lv_obj_get_scroll_x(obj);
    int32_t scroll_y = lv_obj_get_scroll_y(obj);
    // 计算滚动后屏幕中心的图片像素角标
    tilemap.center_world_x = tilemap.center_world_x + (scroll_x - last_scroll_x);
    tilemap.center_world_y = tilemap.center_world_y + (scroll_y - last_scroll_y);
    tilemap.center_rela_x = tilemap.center_world_x % TILE_SIZE;
    tilemap.center_rela_y = tilemap.center_world_y % TILE_SIZE;
    // 计算图片角标
    int32_t map_x = tilemap.center_world_x / TILE_SIZE;
    int32_t map_y = tilemap.center_world_y / TILE_SIZE;
    // 更新最后滚动坐标
    last_scroll_x = scroll_x;
    last_scroll_y = scroll_y;
    if (map_x == tilemap.center_map_x && map_y == tilemap.center_map_y)
    {
        // 如果图片角标没有变化，则不更新地图
        return;
    }
    // 更新地图中心点的图片角标
    tilemap.center_map_x = map_x;
    tilemap.center_map_y = map_y;
    // 重新加载地图
    if (tile_grid_map != NULL)
    {
        calculate_map(obj, tile_grid_map);
    }
}
// 回到原点事件回调
static void ui_roadmap_back_to_origin_event_handler(lv_event_t *e)
{
    if (g_recentering)
    {
        return;
    }
    g_recentering = true;

    // 回到原点时保持当前缩放等级，避免强制切层级导致缺图白屏。
    old_zoom = lv_subject_get_int(&zoomsubject);
    //更新地图原点的世界坐标
    latlon_to_world_pixel_int_f(lv_subject_get_float(&latsubject), lv_subject_get_float(&longsubject), old_zoom, &tilemap.world_x, &tilemap.world_y);
    tilemap.rela_x = tilemap.world_x % TILE_SIZE;
    tilemap.rela_y = tilemap.world_y % TILE_SIZE;
    tilemap.map_x = tilemap.world_x / TILE_SIZE;
    tilemap.map_y = tilemap.world_y / TILE_SIZE;
    // 获取按键对象
    lv_obj_t *obj = lv_event_get_target(e);
    // 将保存在结构体中的用户坐标赋值给屏幕中心坐标
    tilemap.center_world_x = tilemap.world_x;
    tilemap.center_world_y = tilemap.world_y;
    tilemap.center_rela_x = tilemap.rela_x;
    tilemap.center_rela_y = tilemap.rela_y;
    tilemap.center_map_x = tilemap.map_x;
    tilemap.center_map_y = tilemap.map_y;
    // 重新加载地图
    if (tile_grid_map != NULL)
    {
        calculate_map(lv_obj_get_parent(obj), tile_grid_map);
    }

    g_recentering = false;
}
// 滑块值改变事件回调
static void slider_change_event_handler(lv_event_t *e)
{
    if (g_recentering)
    {
        return;
    }

    // 获取滑块对象
    lv_obj_t *obj = lv_event_get_target(e);
    // 获取当前缩放级别
    int zoom = lv_slider_get_value(obj);
    //设置滑块大小
    lv_obj_set_width(obj,20);
    // 更新地图原点的世界坐标
    latlon_to_world_pixel_int_f(lv_subject_get_float(&latsubject), lv_subject_get_float(&longsubject), zoom, &tilemap.world_x, &tilemap.world_y);
    tilemap.rela_x = tilemap.world_x % TILE_SIZE;
    tilemap.rela_y = tilemap.world_y % TILE_SIZE;
    tilemap.map_x = tilemap.world_x / TILE_SIZE;
    tilemap.map_y = tilemap.world_y / TILE_SIZE;

    // 更新像素坐标
    convert_world_pixel(old_zoom, zoom, tilemap.center_world_x, tilemap.center_world_y, &tilemap.center_world_x, &tilemap.center_world_y);
    tilemap.center_rela_x = tilemap.center_world_x % TILE_SIZE;
    tilemap.center_rela_y = tilemap.center_world_y % TILE_SIZE;
    // 计算图片角标
    tilemap.center_map_x = tilemap.center_world_x / TILE_SIZE;
    tilemap.center_map_y = tilemap.center_world_y / TILE_SIZE;
    // 更新旧缩放等级
    old_zoom = zoom;
    // 刷新地图
    if (tile_grid_map != NULL)
    {
        calculate_map(lv_obj_get_parent(obj), tile_grid_map);
    }
}
// 创建函数加载九宫格地图
static void ui_roadmap_loadMap(lv_obj_t *parent)
{
    // 创建容器
    lv_obj_t *map = lv_obj_create(parent);
    tile_grid_map = map;
    // 取消边框，边距
    lv_obj_set_style_border_width(map, 0, 0);
    lv_obj_set_style_pad_all(map, 0, 0);
    lv_obj_set_size(map, TILE_SIZE * 3, TILE_SIZE * 3);
    // 网格布局
    lv_obj_set_layout(map, LV_LAYOUT_GRID);
    // 设置行列描述
    static int32_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    lv_obj_set_grid_dsc_array(map, col_dsc, row_dsc);
    // 去除格子间距
    lv_obj_set_style_pad_row(map, 0, 0);
    lv_obj_set_style_pad_column(map, 0, 0);
    // 获取默认屏幕中心以及用户位置的相对坐标
    latlon_to_world_pixel_int_f(lv_subject_get_float(&latsubject), lv_subject_get_float(&longsubject), lv_subject_get_int(&zoomsubject), &tilemap.world_x, &tilemap.world_y);
    // 计算图片xy图片角标，计算中心点相对于地图边界角标
    tilemap.map_x = tilemap.world_x / TILE_SIZE;
    tilemap.map_y = tilemap.world_y / TILE_SIZE;
    tilemap.rela_x = tilemap.world_x % TILE_SIZE;
    tilemap.rela_y = tilemap.world_y % TILE_SIZE;
    // 初始地图中心点为用户位置
    tilemap.center_world_x = tilemap.world_x;
    tilemap.center_world_y = tilemap.world_y;
    tilemap.center_map_x = tilemap.map_x;
    tilemap.center_map_y = tilemap.map_y;
    tilemap.center_rela_x = tilemap.rela_x;
    tilemap.center_rela_y = tilemap.rela_y;
    // 创建用户位置原点
    origin = lv_obj_create(map);
    lv_obj_set_size(origin, 20, 20);
    lv_obj_set_style_bg_color(origin, lv_palette_main(LV_PALETTE_RED), 0);
    lv_obj_set_style_radius(origin, LV_RADIUS_CIRCLE, 0);
    lv_obj_add_flag(origin, LV_OBJ_FLAG_IGNORE_LAYOUT);
    lv_obj_set_style_border_width(origin, 0, 0);
    lv_obj_set_style_pad_all(origin, 0, 0);
    // 加载地图
    calculate_map(parent, map);
    // 设置原点位置
    // lv_obj_set_pos(origin, TILE_SIZE + tilemap.rela_x - 10, TILE_SIZE + tilemap.rela_y - 10);
}

void ui_roadmap_try_follow_user(void)
{
    if (g_map_view == NULL || tile_grid_map == NULL)
    {
        return;
    }

    float lat_now = lv_subject_get_float(&latsubject);
    float lon_now = lv_subject_get_float(&longsubject);

    // 仅更新用户原点，保持当前屏幕中心不变。
    old_zoom = lv_subject_get_int(&zoomsubject);
    latlon_to_world_pixel_int_f(lat_now, lon_now, old_zoom, &tilemap.world_x, &tilemap.world_y);
    tilemap.rela_x = tilemap.world_x % TILE_SIZE;
    tilemap.rela_y = tilemap.world_y % TILE_SIZE;
    tilemap.map_x = tilemap.world_x / TILE_SIZE;
    tilemap.map_y = tilemap.world_y / TILE_SIZE;

    if (origin != NULL)
    {
        int start_x = tilemap.center_world_x - tilemap.center_rela_x - TILE_SIZE;
        int start_y = tilemap.center_world_y - tilemap.center_rela_y - TILE_SIZE;
        lv_obj_add_flag(origin, LV_OBJ_FLAG_IGNORE_LAYOUT);
        lv_obj_add_flag(origin, LV_OBJ_FLAG_FLOATING);
        lv_obj_move_foreground(origin);
        lv_obj_set_pos(origin, tilemap.world_x - start_x - 10, tilemap.world_y - start_y - 10);
    }
}

void ui_roadmap_create(lv_obj_t *parent)
{
    // 绑定样式
    ui_common_binstyle(parent, &whitestyle);
    // 设置为纵向弹性布局
    lv_obj_set_layout(parent, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    // 去除格子间距
    lv_obj_set_style_pad_row(parent, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_column(parent, 0, LV_PART_MAIN);

    // 地图
    lv_obj_t *map = lv_obj_create(parent);
    g_map_view = map;
    lv_obj_set_flex_grow(map, 9);
    // 取消滚动条
    lv_obj_set_scrollbar_mode(map, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_width(map, lv_pct(100));
    ui_common_binstyle(map, &whitestyle);
    // 获取屏幕宽度与长度
    lv_obj_update_layout(map);
    sw_x = lv_obj_get_width(map);
    sw_y = lv_obj_get_height(map);
    // 关闭滚动惯性
    lv_obj_remove_flag(map, LV_OBJ_FLAG_SCROLL_MOMENTUM);
    // 关闭弹性滚动
    lv_obj_remove_flag(map, LV_OBJ_FLAG_SCROLL_ELASTIC);
    // 添加滚动结束事件回调
    lv_obj_add_event_cb(map, ui_roadmap_scroll_end_event_handler, LV_EVENT_SCROLL_END, NULL);
    // 加载地图
    ui_roadmap_loadMap(map);

    // 添加回到原点的按钮
    lv_obj_t *bth = lv_button_create(map);
    lv_obj_t *label = lv_label_create(bth);
    // 设置按钮文本为水滴
    lv_label_set_text(label, LV_SYMBOL_TINT);
    // 设置按钮大小为25*25
    lv_obj_set_size(bth, 25, 25);
    // 设置按钮位置为左下角，距离右边和下边都为10像素
    lv_obj_align(bth, LV_ALIGN_BOTTOM_LEFT, 10, -10);
    // 水滴位置为按钮中心
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
    // 按钮置顶，忽略布局，不被滚动影响
    lv_obj_add_flag(bth, LV_OBJ_FLAG_FLOATING | LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_OVERFLOW_VISIBLE);
    // 按钮事件回调，点击后回到原点
    lv_obj_add_event_cb(bth, ui_roadmap_back_to_origin_event_handler, LV_EVENT_CLICKED, NULL);

    // 添加滚动条调整地图缩放级别，这个滚动条用有加减号的滑块表示，范围3-14，初始值为14
    lv_obj_t *slider = lv_slider_create(map);
    // 范围3-14
    lv_slider_set_range(slider, 3, 14);
    // 保存旧缩放等级
    old_zoom = lv_subject_get_int(&zoomsubject);
    // 与观察者绑定，改变值时更新地图
    lv_slider_bind_value(slider, &zoomsubject);
    // // 初始值为14
    // lv_slider_set_value(slider, 14, LV_ANIM_OFF);
    // 设置大小8*150
    lv_obj_set_size(slider, 8, 150);
    // 右侧居中
    lv_obj_align(slider, LV_ALIGN_RIGHT_MID, -10, 0);
    // 按钮置顶，忽略布局，不被滚动影响
    lv_obj_add_flag(slider, LV_OBJ_FLAG_FLOATING | LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_OVERFLOW_VISIBLE);
    // 添加值改变事件回调，改变值时更新地图
    lv_obj_add_event_cb(slider, slider_change_event_handler, LV_EVENT_VALUE_CHANGED, NULL);

    // 数据
    lv_obj_t *data = lv_obj_create(parent);
    lv_obj_set_flex_grow(data, 1);
    lv_obj_set_width(data, lv_pct(100));
    ui_common_binstyle(data, &graystyle);

    // 速度标签
    lv_obj_t *speedlabel = lv_label_create(data);
    lv_label_bind_text(speedlabel, &speedsubject, "%.1f km/h");
    lv_obj_align(speedlabel, LV_ALIGN_LEFT_MID, 10, 0);
    // 里程标签
    lv_obj_t *distancelabel = lv_label_create(data);
    lv_label_bind_text(distancelabel, &distancesubject, "%.2f km");
    lv_obj_align(distancelabel, LV_ALIGN_RIGHT_MID, -10, 0);
}
