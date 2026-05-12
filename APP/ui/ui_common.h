#ifndef __UI_COMMON_H__
#define __UI_COMMON_H__
#include "lvgl.h"
#include <stdio.h>
#include <math.h>
#define M_PI_F 3.14159265358979323846f
// 卫星数量
extern lv_subject_t satesubject;
// 骑行速度
extern lv_subject_t speedsubject;
// 骑行里程
extern lv_subject_t distancesubject;
// 坡度
extern lv_subject_t slopesubject;
// 经度
extern lv_subject_t longsubject;
// 纬度
extern lv_subject_t latsubject;
// 骑行时间
extern lv_subject_t timesubject;
// 缩放等级
extern lv_subject_t zoomsubject;
// 样式
extern lv_subject_t stylesubject;
// 创建样式，黑，白，灰
extern lv_style_t darkstyle;
extern lv_style_t whitestyle;
extern lv_style_t graystyle;
extern const char * languages[];
extern const char * tags[];
extern const char * translations[];
// 设置样式
void ui_common_binstyle(lv_obj_t *obj, lv_style_t *style);
void ui_common_bindlanguage(lv_obj_t *obj, const char *tag);
void latlon_to_world_pixel_int_f(float lat, float lon, int zoom, int *px, int *py);
void convert_world_pixel(int old_zoom, int new_zoom,
                         int old_x, int old_y,
                         int *new_x, int *new_y);

#endif /* __UI_COMMON_H__ */
