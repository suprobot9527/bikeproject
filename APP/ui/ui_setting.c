#include "ui_setting.h"



void sw_event(lv_event_t * e){
    // 获取事件发生的对象
    lv_obj_t *obj = lv_event_get_target_obj(e);
    // 获取开关状态
    bool state = lv_obj_has_state(obj, LV_STATE_CHECKED);
    // 根据开关状态切换样式
    if(state){
        lv_subject_set_int(&stylesubject, 1);
    }else{
        lv_subject_set_int(&stylesubject, 0);
    }
}
void dropdown_event(lv_event_t * e){
    // 获取事件发生的对象
    lv_obj_t *obj = lv_event_get_target_obj(e);
    //获取下拉框角标
    uint32_t selected = lv_dropdown_get_selected(obj);
    // 设置语言
        lv_translation_set_language(languages[selected]);
}

void ui_setting_create(lv_obj_t *parent){
    //为接收到的页面添加样式
    ui_common_binstyle(parent, &whitestyle);
    //创建容器
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont, lv_pct(100), lv_pct(40));
    lv_obj_set_pos(cont, 0, 10);
    lv_obj_set_style_pad_all(cont,8, 0);
    ui_common_binstyle(cont, &whitestyle);
    //设置排列方式为网格布局
    lv_obj_set_layout(cont, LV_LAYOUT_GRID);
    //设置行列描述2*2
    static int32_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    lv_obj_set_grid_dsc_array(cont, col_dsc, row_dsc);

    //创建子组件
    lv_obj_t *label = lv_label_create(cont);
    //lv_label_set_text(label, "language");
    ui_common_bindlanguage(label,tags[5]);
    lv_obj_set_grid_cell(label, LV_GRID_ALIGN_START, 0, 1, LV_GRID_ALIGN_CENTER, 0, 1);
    //创建下拉选择框
    lv_obj_t *dropdown = lv_dropdown_create(cont);
    ui_common_binstyle(dropdown, &whitestyle);
    lv_dropdown_set_options(dropdown, "English\nChinese");
    lv_obj_set_grid_cell(dropdown, LV_GRID_ALIGN_STRETCH, 1, 1, LV_GRID_ALIGN_CENTER, 0, 1);
    lv_obj_add_event_cb(dropdown, dropdown_event, LV_EVENT_VALUE_CHANGED, NULL);
    //获取下拉选项框
    lv_obj_t *ddlist = lv_dropdown_get_list(dropdown);
    ui_common_binstyle(ddlist, &whitestyle);
    //样式切换
    lv_obj_t *modelabel = lv_label_create(cont);
    //lv_label_set_text(modelabel, "Dark Mode");
    ui_common_bindlanguage(modelabel,tags[6]);
    lv_obj_set_grid_cell(modelabel, LV_GRID_ALIGN_START, 0, 1, LV_GRID_ALIGN_CENTER, 1, 1);
    //模式切换开关
    lv_obj_t *sw = lv_switch_create(cont);
    lv_obj_set_grid_cell(sw, LV_GRID_ALIGN_END, 1, 1, LV_GRID_ALIGN_CENTER, 1, 1);
    lv_obj_add_event_cb(sw, sw_event, LV_EVENT_VALUE_CHANGED, NULL);

}
