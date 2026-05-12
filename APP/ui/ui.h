#ifndef __UI_H__
#define __UI_H__
#include "lvgl.h"
#include <stdio.h>
#include "ui_common.h"
#include "ui_setting.h"
#include "ui_general.h"
#include "ui_roadmap.h"

void ui_create(void);
//根据电压调节电量图标  
void ui_update_power(float voltage,bool is_charging);

#endif /* __UI_H__ */
