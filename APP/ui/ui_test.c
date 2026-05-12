#include "ui_test.h"
#include "lvgl.h"
#include <stdio.h>

static int count = 0;
lv_obj_t *bt;
lv_obj_t *label;
void button_event_cb_t(lv_event_t *e)
{
    // 获取事件发生的对象
    lv_obj_t *obj = lv_event_get_target_obj(e);
    printf(" %d\n", obj == bt);
    // 获取传入的数据
    int p = (int)lv_event_get_user_data(e);
    printf("p: %d\n", p);
    // 获取事件编码
    lv_event_code_t code = lv_event_get_code(e);
    printf("event code: %d\n", code);
    // 修改标签文本
    lv_label_set_text_fmt(label, "click=%d", ++count);
}
void bt_event(lv_event_t *e)
{
    printf("bt_event\n");
}

void ui_test_create(void)
{
    // 获取屏幕
    lv_obj_t *scr = lv_scr_act();
    // //创建一个通用组件
    // lv_obj_t * label = lv_obj_create(scr);
    // //设置位置
    // lv_obj_set_pos(label, 20, 10);
    // //设置组件大小
    // // lv_obj_set_height(label, 50);
    // // lv_obj_set_width(label, 200);
    // //lv_obj_set_size(label, 200, 50);
    // lv_obj_set_size(label,lv_pct(80), lv_pct(20));

    // //创建文本组件
    // lv_obj_t * label = lv_label_create(scr);
    // lv_label_set_text(label, "Hello LVGL!");
    // //设置滚动条
    // lv_obj_t * slider = lv_slider_create(scr);
    // //设置滚动条范围
    // lv_slider_set_range(slider, 0, 100);
    // //设置滚动条初始值
    // lv_slider_set_value(slider, 30, LV_ANIM_OFF);
    // //设置位置
    // lv_obj_set_pos(slider, lv_pct(20), lv_pct(50));
    // //设置大小
    // lv_obj_set_size(slider, 100, 20);

    // //部件的创建和删除
    // lv_obj_t * label = lv_obj_create(scr);
    // lv_obj_set_pos(label, 20, 10);
    // lv_obj_t *slider = lv_slider_create(scr);
    // lv_obj_set_pos(slider, 20, 50);
    // //删除组件
    // lv_obj_delete_delayed(slider, 5000); // 5秒后删除slider组件

    // // 父子层级
    // lv_obj_t *div1 = lv_obj_create(scr);
    // // 设置四个方向的内边距
    // lv_obj_set_style_pad_all(div1, 0, 0);
    // lv_obj_t *div1_sub1 = lv_obj_create(div1);
    // lv_obj_set_style_bg_color(div1_sub1, lv_palette_main(LV_PALETTE_RED), 0);
    // lv_obj_t *div1_sub2 = lv_obj_create(div1);
    // lv_obj_set_style_bg_color(div1_sub2, lv_palette_main(LV_PALETTE_BLUE), 0);
    // lv_obj_set_size(div1_sub2, lv_pct(50), lv_pct(50));
    // lv_obj_t *div2 = lv_obj_create(scr);
    // lv_obj_t *div2_sub1 = lv_obj_create(div2);
    // lv_obj_set_style_bg_color(div2_sub1, lv_palette_main(LV_PALETTE_GREEN), 0);
    // lv_obj_set_pos(div2, 100, 100);
    // lv_obj_t *div2_ssub1 = lv_obj_create(div2_sub1);
    // lv_obj_set_name(div2_ssub1, "div2_ssub1");
    // // 获取组件的父组件
    // lv_obj_t *p2 = lv_obj_get_parent(div2_sub1);
    // printf(" %d\n", div2 == p2);
    // // 改变组件的父组件
    // lv_obj_set_parent(div2_sub1, div1);
    // printf(" %d\n", div2 == p2);
    // printf(" %d\n", div1 == p2);
    // lv_obj_set_pos(div2_sub1, 50, 50);
    // lv_obj_set_size(div2_sub1, lv_pct(20), lv_pct(20));
    // //获取指定角标的子组件(直接子组件)
    // lv_obj_t *c1 = lv_obj_get_child(div1, 0);
    // printf(" %d\n", div1_sub1 == c1);
    // //根据名称查找子级(不需要直接子级，需要改配置LV_USE_OBJ_NAME为1)
    // lv_obj_t *c2 = lv_obj_get_child_by_name(div1, "div2_ssub1");
    // lv_obj_t *c3 = lv_obj_find_by_name(div1, "div2_ssub1");
    // printf(" %d\n", div2_ssub1 == c2);
    // printf(" %d\n", div2_ssub1 == c3);
    // //获取当前节点在父节点中的索引
    // uint16_t index = lv_obj_get_index(div1_sub2);
    // printf(" %d\n", index);
    // //移动子节点在父节点中的位置
    // lv_obj_move_to_index(div1_sub2, 0);
    // index = lv_obj_get_index(div1_sub2);
    // printf(" %d\n", index);
    // lv_obj_set_size(div1_sub1, lv_pct(80), lv_pct(80));
    // lv_obj_set_pos(div1_sub1, 20, 20);
    // //交换两个子节点的位置
    // lv_obj_swap(div1_sub1, div1_sub2);

    // //位置与尺寸
    // lv_obj_t *div1 = lv_obj_create(scr);
    // lv_obj_t *div1_sub1 = lv_obj_create(div1);
    // lv_obj_set_size(div1_sub1, 100, 80);
    // //设置组件属性后不会立即加入到组件里面，需要刷新(与vtaskdelect的关联)
    // lv_obj_update_layout(div1_sub1);
    // int32_t width = lv_obj_get_width(div1_sub1);
    // int32_t height = lv_obj_get_height(div1_sub1);
    // printf("width: %ld, height: %ld\n", width, height);
    // lv_obj_set_pos(div1, 100, 100);

    // //盒子模型
    // //使用默认的位置大小会导致绝对位置模式边距等属性失效，所以需要进入自由设置确定位置和大小
    // lv_obj_t *div1 = lv_obj_create(scr);
    // //边框宽度
    // lv_obj_set_style_border_width(div1, 4, LV_PART_MAIN);
    // //边框颜色
    // lv_obj_set_style_border_color(div1, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN);
    // //设置内边距
    // lv_obj_set_style_pad_all(div1, 0, 0);
    // //设置圆角
    // lv_obj_set_style_radius(div1, 0, 0);
    // lv_obj_t *sub1 = lv_obj_create(div1);
    // lv_obj_set_size(sub1, lv_pct(100), lv_pct(100));
    // //边框宽度
    // lv_obj_set_style_border_width(sub1, 4, LV_PART_MAIN);
    // //边框颜色
    // lv_obj_set_style_border_color(sub1, lv_palette_main(LV_PALETTE_BLUE), LV_PART_MAIN);
    // //设置外边距
    // lv_obj_set_style_margin_all(sub1, 10, 0);
    // //设置背景颜色
    // lv_obj_set_style_bg_color(sub1, lv_palette_main(LV_PALETTE_GREEN), LV_PART_MAIN);
    // lv_obj_set_style_radius(sub1, 0, 0);

    // //组件的部件与状态
    // lv_obj_t * slider = lv_slider_create(scr);
    // //设置滚动条范围
    // lv_slider_set_range(slider, 0, 90);
    // //设置滚动条初始值
    // lv_slider_set_value(slider, 30, LV_ANIM_OFF);
    // lv_obj_set_pos(slider, 20, 20);
    // lv_obj_set_size(slider, 8, 100);
    // //设置背景颜色(PART决定样式作用于哪个部件，STATE决定样式什么时候生效)
    // lv_obj_set_style_bg_color(slider, lv_palette_main(LV_PALETTE_RED), LV_PART_KNOB|LV_STATE_DEFAULT);
    // lv_obj_t * bt = lv_button_create(scr);
    // lv_obj_set_style_bg_color(bt, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN|LV_STATE_HOVERED);

    // 图层（后创建的同级会覆盖先创建的同级）

    // 样式
    // 第一种方式：直接设置样式属性
    //  lv_obj_t *div1 = lv_obj_create(scr);
    //  lv_obj_set_style_border_width(div1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    //  lv_obj_set_style_border_color(div1, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN|LV_STATE_DEFAULT);
    // 第二种方式：创建样式对象，设置样式属性，应用样式对象
    //  static lv_style_t style1;
    //  lv_style_init(&style1);
    //  //设置边框宽度
    //  lv_style_set_border_width(&style1, 4);
    //  //设置边框颜色
    //  lv_style_set_border_color(&style1, lv_palette_main(LV_PALETTE_BLUE));
    //  lv_style_set_pad_all(&style1, 0);
    //  //应用样式对象
    //  lv_obj_t *div1 = lv_obj_create(scr);
    //  lv_obj_t *div2 = lv_obj_create(scr);
    //  lv_obj_add_style(div1, &style1, 0);
    //  lv_obj_add_style(div2, &style1, 0);
    //  lv_obj_set_pos(div2, 20, 20);

    // // 观察者
    // //  lv_subject_t subject;
    // //  lv_subject_init_int(&subject,0);
    // //  //改变观察者的值
    // //  lv_subject_set_int(&subject, 10);
    // //  //获取观察者的值
    // //  int32_t value = lv_subject_get_int(&subject);
    // //  printf("value: %ld\n", value);
    // // 观察者
    // lv_subject_t subject;
    // lv_subject_init_int(&subject, 10);
    // lv_obj_t *div1 = lv_obj_create(scr);
    // lv_obj_set_size(div1, lv_pct(100), lv_pct(100));
    // // 在 div1 容器中创建一个标签 (Label) 对象，用于显示文字
    // lv_obj_t *div1_sub1 = lv_label_create(div1);
    // // 将标签对齐到父容器 div1 的正上方中间，x 和 y 方向的偏移量均为 0
    // lv_obj_align(div1_sub1, LV_ALIGN_TOP_MID, 0, 0);
    // // 设置标签的文本内容，支持类似 printf 的格式化
    // // 参数依次是：标签对象、格式字符串、要填入的整数值
    // lv_label_bind_text(div1_sub1, &subject, "Hello LVGL! %d");//把label与观察者绑定，观察者的值改变时，标签的文本会自动更新
    // //
    // lv_obj_t *div1_sub2 = lv_label_create(div1);
    // // 将标签对齐到父容器 div1 的中心位置，x 和 y 方向的偏移量均为 0
    // lv_obj_align(div1_sub2, LV_ALIGN_CENTER, 0, 0);
    // lv_label_bind_text(div1_sub2, &subject, "Hello LVGL! %d");
    // lv_obj_t *div1_sub3 = lv_label_create(div1);
    // // 将标签对齐到父容器 div1 的正下方中间，x 和 y 方向的偏移量均为 0
    // lv_obj_align(div1_sub3, LV_ALIGN_BOTTOM_MID, 0, 0);
    // lv_label_bind_text(div1_sub3, &subject, "Hello LVGL! %d");
    // lv_subject_set_int(&subject, 20);

    // // 通过观察者实现样式切换
    // lv_subject_t subject;
    // lv_subject_init_int(&subject, 0);
    // // 设置两个样式对象
    // static lv_style_t style1, style2;
    // lv_style_init(&style1);
    // lv_style_set_bg_color(&style1, lv_color_black());
    // lv_style_set_text_color(&style1, lv_color_white());
    // lv_style_set_border_width(&style1, 4);
    // lv_style_set_border_color(&style1, lv_palette_main(LV_PALETTE_RED));
    // lv_style_init(&style2);
    // lv_style_set_bg_color(&style2, lv_color_white());
    // lv_style_set_text_color(&style2, lv_color_black());
    // lv_style_set_border_width(&style2, 0);
    // lv_obj_t *div1 = lv_obj_create(scr);
    // lv_obj_t *lab1 = lv_label_create(div1);
    // lv_label_set_text(lab1, "LAB1");
    // // 将 div1 对象的主体默认样式 &style1 绑定到数据源 subject
    // // 第二个参数选择器为 0（等同于 LV_PART_MAIN | LV_STATE_DEFAULT）
    // // 最后一个参数 0：从 subject 数据的起始位置读取值（偏移量为0），根据这个值来决定样式的应用
    // // 例如，若 subject 是一个 int 数组，则绑定的是 subject[0] 的值
    // lv_obj_bind_style(div1, &style1, 0, &subject, 0);
    // // 将 div1 的另一个样式 &style2 也绑定到同一个数据源 subject
    // // 第二个参数选择器同样为 0，但偏移量改为 1
    // // 最后一个参数 1：跳过 subject 数据的前1个“单位”，从第2个位置开始读取
    // // 例如，若 subject 是 int 数组，这里绑定的是 subject[1] 的值
    // // 这样，同一个数据源的不同字段可以分别控制对象的不同样式属性
    // lv_obj_bind_style(div1, &style2, 0, &subject, 1);
    // lv_obj_t *div2 = lv_obj_create(scr);
    // lv_obj_set_pos(div2, 100, 100);
    // lv_obj_t *lab2 = lv_label_create(div2);
    // lv_label_set_text(lab2, "LAB2");
    // lv_obj_bind_style(div2, &style2, 0, &subject, 0);
    // lv_obj_bind_style(div2, &style1, 0, &subject, 1);
    // lv_subject_set_int(&subject, 0);

    // 事件
    //    label = lv_label_create(scr);
    //    lv_label_set_text_fmt(label, "click=%d", count);
    //     bt = lv_button_create(scr);
    //     lv_obj_t *la1 = lv_label_create(bt);
    //     lv_label_set_text(la1, "click me");
    //     lv_obj_set_pos(bt, 20, 20);
    //     //添加点击事件
    //     lv_obj_add_event_cb(bt,button_event_cb_t,LV_EVENT_PRESSED,(void*)10);

    // // 标记
    // lv_obj_t *div = lv_obj_create(scr);
    // lv_obj_set_size(div, 80, 100);
    // lv_obj_t *sub = lv_obj_create(div);
    // lv_obj_set_size(sub, 200, 300);
    // // //删除点击事件的标记
    // // lv_obj_remove_flag(div,LV_OBJ_FLAG_CLICKABLE);
    // // 删除滚动事件的标记
    // lv_obj_remove_flag(div, LV_OBJ_FLAG_SCROLLABLE);
    // lv_obj_add_event_cb(div, bt_event, LV_EVENT_PRESSED, (void *)10);

    // // 弹性布局
    // lv_obj_t *div = lv_obj_create(scr);
    // lv_obj_set_size(div, lv_pct(100), lv_pct(50));
    // // 设置布局方式为弹性布局(横向)
    // lv_obj_set_flex_flow(div, LV_FLEX_FLOW_ROW);
    // //设置对齐方式,组件，主轴方向对齐方式，交叉轴对齐方式，换行时的交叉轴对齐方式
    // lv_obj_set_flex_align(div, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_END);
    // // 设置组件之间的间距(左右，上下)
    // lv_obj_set_style_pad_row(div, 0, 0);
    // lv_obj_set_style_pad_column(div, 0, 0);
    // // 设置外边距
    // lv_obj_set_style_pad_all(div, 0, 0);
    // // 设置子组件
    // lv_obj_t *div_sub1 = lv_obj_create(div);
    // lv_obj_set_style_bg_color(div_sub1, lv_palette_main(LV_PALETTE_RED), 0);
    // lv_obj_set_height(div_sub1, 40);
    // // 设置子组件占比
    // // lv_obj_set_flex_grow(div_sub1, 1);
    // lv_obj_t *div_sub2 = lv_obj_create(div);
    // lv_obj_set_style_bg_color(div_sub2, lv_palette_main(LV_PALETTE_BLUE), 0);
    // lv_obj_set_height(div_sub2, 60);
    // // lv_obj_set_flex_grow(div_sub2, 2);
    // lv_obj_t *div_sub3 = lv_obj_create(div);
    // lv_obj_set_style_bg_color(div_sub3, lv_palette_main(LV_PALETTE_GREEN), 0);
    // lv_obj_set_height(div_sub3, 80);
    // // lv_obj_set_flex_grow(div_sub3, 2);
    // // 设置外边距
    // lv_obj_set_style_border_width(div_sub1, 0, 0);
    // lv_obj_set_style_border_width(div_sub2, 0, 0);
    // lv_obj_set_style_border_width(div_sub3, 0, 0);

    // // 网格布局
    // lv_obj_t *div = lv_obj_create(scr);
    // lv_obj_set_size(div, lv_pct(100), lv_pct(50));
    // lv_obj_set_style_pad_all(div, 0, 0);
    // // // 设置组件之间的间距(左右，上下)
    // lv_obj_set_style_pad_row(div, 0, 0);
    // lv_obj_set_style_pad_column(div, 0, 0);
    // // 设置布局方式为网格布局
    // lv_obj_set_layout(div, LV_LAYOUT_GRID);
    // // 指定行列描述LV_GRID_FR(1)表示占剩余空间的1份，LV_GRID_TEMPLATE_LAST表示行列描述的结束
    // static int32_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(2), LV_GRID_FR(2), LV_GRID_TEMPLATE_LAST};
    // static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    // // 将行列数据加入到布局中
    // lv_obj_set_grid_dsc_array(div, col_dsc, row_dsc);
    // // 设置子组件
    // lv_obj_t *div_sub1 = lv_obj_create(div);
    // lv_obj_set_style_bg_color(div_sub1, lv_palette_main(LV_PALETTE_RED), 0);
    // // 设置组件在网格中的位置，占据横两个，纵两个
    // lv_obj_set_grid_cell(div_sub1, LV_GRID_ALIGN_STRETCH, 0, 2, LV_GRID_ALIGN_STRETCH, 0, 2);
    // lv_obj_t *div_sub2 = lv_obj_create(div);
    // lv_obj_set_style_bg_color(div_sub2, lv_palette_main(LV_PALETTE_BLUE), 0);
    // // 设置组件在网格中的位置，占据横1个，纵2个
    // lv_obj_set_grid_cell(div_sub2, LV_GRID_ALIGN_STRETCH, 2, 1, LV_GRID_ALIGN_STRETCH, 0, 2);
    // lv_obj_t *div_sub3 = lv_obj_create(div);
    // lv_obj_set_style_bg_color(div_sub3, lv_palette_main(LV_PALETTE_GREEN), 0);
    // // 设置组件在网格中的位置，占据横3个，纵1个
    // lv_obj_set_grid_cell(div_sub3, LV_GRID_ALIGN_STRETCH, 0, 3, LV_GRID_ALIGN_STRETCH, 2, 1);
    // // 取消外边距
    // lv_obj_set_style_border_width(div_sub1, 0, 0);
    // lv_obj_set_style_border_width(div_sub2, 0, 0);
    // lv_obj_set_style_border_width(div_sub3, 0, 0);

    // // 滚动
    //  lv_obj_t *div = lv_obj_create(scr);
    // lv_obj_set_size(div, lv_pct(100), lv_pct(50));

    // lv_obj_t *div_sub1 = lv_obj_create(div);
    // lv_obj_set_style_bg_color(div_sub1, lv_palette_main(LV_PALETTE_RED), 0);
    // lv_obj_set_size(div_sub1,300,30);

    // lv_obj_t *div_ssub1 = lv_obj_create(div_sub1);
    // lv_obj_set_style_bg_color(div_ssub1, lv_palette_main(LV_PALETTE_BLUE), 0);
    // lv_obj_set_size(div_ssub1,500,20);

}
