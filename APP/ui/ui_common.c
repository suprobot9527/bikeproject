#include "ui_common.h"

// 卫星数量
lv_subject_t satesubject;
// 骑行速度
lv_subject_t speedsubject;
// 骑行里程
lv_subject_t distancesubject;
// 坡度
lv_subject_t slopesubject;
// 经度
lv_subject_t longsubject;
// 纬度
lv_subject_t latsubject;
// 骑行时间
lv_subject_t timesubject;
// 缩放等级
lv_subject_t zoomsubject;
// 样式观察者
lv_subject_t stylesubject;

// 创建样式，黑，白，灰
lv_style_t darkstyle;
lv_style_t whitestyle;
lv_style_t graystyle;

const char * tags[] = { "Stopped","Running","Roadmap","General","Setting","Language","Dark Mode", NULL};
const char * languages[] = {"English", "Chinese", NULL};
const char * translations[] = {
    "Stopped","停止中 ",
    "Running","运动中 ",
    "Roadmap","路书",
    "General","通用",
    "Setting","设置",
    "Language","语言",
    "Dark Mode","深色模式"
};
//替换标签文本
static void on_language_change(lv_event_t * e)
{
    lv_obj_t * label      = lv_event_get_target_obj(e);
    const char * tag      = (const char *) lv_event_get_user_data(e);
    /* You can get the new language with `lv_event_get_param`*/
    // const char * language = (const char *) lv_event_get_param(e);
    // LV_UNUSED(language);
    lv_label_set_text(label, lv_tr(tag));
}
// 设置样式
void ui_common_binstyle(lv_obj_t *obj, lv_style_t *style)
{
    lv_obj_bind_style(obj, style, 0, &stylesubject, 0);
    lv_obj_bind_style(obj, &darkstyle, 0, &stylesubject, 1);
}
//为标签绑定翻译
void ui_common_bindlanguage(lv_obj_t *obj, const char *tag)
{
    //设置标签当前展示的文字
    lv_label_set_text(obj, lv_tr(tag));
    lv_obj_add_event_cb(obj, on_language_change, LV_EVENT_TRANSLATION_LANGUAGE_CHANGED, (void *)tag);
}



/**
 * @brief 经纬度转世界像素整数坐标（经纬度用 float）
 * @param lat   纬度（float），范围 [-85.051129, 85.051129]
 * @param lon   经度（float），范围 [-180, 180]
 * @param zoom  缩放级别（int），0 ~ 22+
 * @param px    输出世界像素 x 坐标（int *）
 * @param py    输出世界像素 y 坐标（int *）
 */
void latlon_to_world_pixel_int_f(float lat, float lon, int zoom, int *px, int *py)
{
    int map_size = 256 << zoom;  // 地图总尺寸 = 256 * 2^zoom

    // 经度 → x（0~1）
    float x = (lon + 180.0f) / 360.0f;

    // 纬度 → y（Web Mercator）
    float lat_rad = lat * M_PI_F / 180.0f;
    float y = 0.5f - logf(tanf(M_PI_F / 4.0f + lat_rad / 2.0f)) / (2.0f * M_PI_F);

    // 转为像素并截断取整
    *px = (int)(x * (float)map_size);
    *py = (int)(y * (float)map_size);

    // 边界裁剪
    if (*px < 0) *px = 0;
    if (*px >= map_size) *px = map_size - 1;
    if (*py < 0) *py = 0;
    if (*py >= map_size) *py = map_size - 1;
}

/**
 * @brief 根据旧缩放等级的世界像素坐标，计算新缩放等级的世界像素坐标
 * @param old_zoom   旧的缩放等级
 * @param new_zoom   新的缩放等级
 * @param old_x      旧缩放等级下的世界像素 X 坐标
 * @param old_y      旧缩放等级下的世界像素 Y 坐标
 * @param new_x      输出新缩放等级下的世界像素 X 坐标
 * @param new_y      输出新缩放等级下的世界像素 Y 坐标
 */
void convert_world_pixel(int old_zoom, int new_zoom,
                         int old_x, int old_y,
                         int *new_x, int *new_y)
{
    if (old_zoom == new_zoom) {
        *new_x = old_x;
        *new_y = old_y;
        return;
    }

    // 缩放倍率 = 2^(new_zoom - old_zoom)
    double scale = pow(2.0, new_zoom - old_zoom);

    // 使用 lround 进行四舍五入取整，保证正负坐标均可正确处理
    *new_x = (int)lround(old_x * scale);
    *new_y = (int)lround(old_y * scale);
}
