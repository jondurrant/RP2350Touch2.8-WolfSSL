/*
 * Widgets.h
 *
 *  Created on: 4 Aug 2025
 *      Author: jondurrant
 */

#ifndef EXP_LVGLDASHBOARD_SRC_WIDGETS_H_
#define EXP_LVGLDASHBOARD_SRC_WIDGETS_H_

#include "lvgl.h"
#include "src/core/lv_obj.h"
#include "src/misc/lv_area.h"

#define PINLEN 4

class Widgets {
public:
	Widgets();
	virtual ~Widgets();

	void init();

	static void clickEventCB(lv_event_t * event);
	void clickEventHandler(lv_event_t * event);


private:

	void initTile1();

	lv_obj_t *xTV;
	lv_obj_t *xTile1;
	lv_style_t xStyleTile;
	lv_style_t xLabelSt;

	lv_obj_t * pPinLbl;
	lv_obj_t * pFoundLbl;
	lv_obj_t * pPad ;

	static const char * pBtnMap[] ;

	char xPin[PINLEN + 1];

	char xMasterPin[PINLEN + 5];
	char * pCmdPin;

};

#endif /* EXP_LVGLDASHBOARD_SRC_WIDGETS_H_ */
