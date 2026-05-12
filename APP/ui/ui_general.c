#include "ui_general.h"

void ui_general_create(lv_obj_t *parent)
{
    // 绑定样式
    ui_common_binstyle(parent, &whitestyle);
    // 设置内边距
    lv_obj_set_style_pad_all(parent, 10, 0);
    // 创建容器
    lv_obj_t *cont = lv_obj_create(parent);
    ui_common_binstyle(cont, &whitestyle);
    lv_obj_set_size(cont, lv_pct(100), lv_pct(100));
    // lv_obj_set_style_bg_color(cont, lv_palette_main(LV_PALETTE_BLUE), 0);
    // 设置圆角
    lv_obj_set_style_radius(cont, 8, 0);
    // 设置排列方式为网格布局
    lv_obj_set_layout(cont, LV_LAYOUT_GRID);
    // 设置列行描述
    static int32_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    static int32_t row_dsc[] = {LV_GRID_FR(5), LV_GRID_FR(3), LV_GRID_FR(3), LV_GRID_TEMPLATE_LAST};
    lv_obj_set_grid_dsc_array(cont, col_dsc, row_dsc);
    // 速度
    lv_obj_t *speedlabel = lv_label_create(cont);
    lv_label_bind_text(speedlabel, &speedsubject, "%.1f km/h");
    lv_obj_set_grid_cell(speedlabel, LV_GRID_ALIGN_STRETCH, 0, 2, LV_GRID_ALIGN_STRETCH, 0, 1);
    lv_obj_set_style_border_width(speedlabel, 2, 0);
    lv_obj_set_style_border_color(speedlabel, lv_palette_main(LV_PALETTE_BLUE), 0);
    lv_obj_set_style_radius(speedlabel, 8, 0);
    lv_obj_set_style_text_align(speedlabel, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_top(speedlabel, 40, 0);

    // 坡度
    lv_obj_t *slopelabel = lv_label_create(cont);
    lv_label_bind_text(slopelabel, &slopesubject, "%d %%");
    lv_obj_set_grid_cell(slopelabel, LV_GRID_ALIGN_STRETCH, 1, 1, LV_GRID_ALIGN_STRETCH, 1, 1);
    lv_obj_set_style_border_width(slopelabel, 2, 0);
    lv_obj_set_style_border_color(slopelabel, lv_palette_main(LV_PALETTE_BLUE), 0);
    lv_obj_set_style_radius(slopelabel, 8, 0);
    lv_obj_set_style_text_align(slopelabel, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_top(slopelabel, 17, 0);
    // 里程
    lv_obj_t *distancelabel = lv_label_create(cont);
    lv_label_bind_text(distancelabel, &distancesubject, "%.2f km");
    lv_obj_set_grid_cell(distancelabel, LV_GRID_ALIGN_STRETCH, 0, 1, LV_GRID_ALIGN_STRETCH, 1, 1);
    lv_obj_set_style_border_width(distancelabel, 2, 0);
    lv_obj_set_style_border_color(distancelabel, lv_palette_main(LV_PALETTE_BLUE), 0);
    lv_obj_set_style_radius(distancelabel, 8, 0);
    lv_obj_set_style_text_align(distancelabel, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_top(distancelabel, 17, 0);
    // 经纬度
    lv_obj_t *sub = lv_obj_create(cont);
    ui_common_binstyle(sub, &whitestyle);
    lv_obj_set_size(sub, lv_pct(100), lv_pct(100));
    lv_obj_set_grid_cell(sub, LV_GRID_ALIGN_STRETCH, 0, 1, LV_GRID_ALIGN_STRETCH, 2, 1);
    lv_obj_set_style_border_width(sub, 2, 0);
    lv_obj_set_style_border_color(sub, lv_palette_main(LV_PALETTE_BLUE), 0);
    lv_obj_set_style_radius(sub, 8, 0);
    // 经度
    lv_obj_t *longlabel = lv_label_create(sub);
    lv_label_bind_text(longlabel, &longsubject, "%.5f");
    lv_obj_set_size(longlabel, lv_pct(100), lv_pct(45));
    lv_obj_align(longlabel, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_set_style_text_align(longlabel, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_top(longlabel, 5, 0);
    // 纬度
    lv_obj_t *latlabel = lv_label_create(sub);
    lv_label_bind_text(latlabel, &latsubject, "%.5f");
    lv_obj_set_size(latlabel, lv_pct(100), lv_pct(45));
    lv_obj_align(latlabel, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_set_style_text_align(latlabel, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_bottom(latlabel, 5, 0);
    // 时间
    lv_obj_t *timelabel = lv_label_create(cont);
    lv_label_bind_text(timelabel, &timesubject, "%s");
    lv_obj_set_grid_cell(timelabel, LV_GRID_ALIGN_STRETCH, 1, 1, LV_GRID_ALIGN_STRETCH, 2, 1);
    lv_obj_set_style_border_width(timelabel, 2, 0);
    lv_obj_set_style_border_color(timelabel, lv_palette_main(LV_PALETTE_BLUE), 0);
    lv_obj_set_style_radius(timelabel, 8, 0);
    lv_obj_set_style_text_align(timelabel, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_top(timelabel, 17, 0);

}
