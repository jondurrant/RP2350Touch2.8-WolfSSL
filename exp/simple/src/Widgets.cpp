/*
 * Widgets.cpp
 *
 *  Created on: 4 Aug 2025
 *      Author: jondurrant
 */

#include "Widgets.h"
#include <cstdio>
#include "NVSOnboard.h"
#include "pico/rand.h"

#define PIN "PIN"


 const char * Widgets::pBtnMap[] = {
		"1", "2", "3", "\n",
		"4", "5", "6", "\n",
        "7", "8", "9",  "\n",
		"DEL", "0", "GO", ""
       };



Widgets::Widgets() {
	memcpy(xPin, 0, PINLEN+1);



}

Widgets::~Widgets() {
	// TODO Auto-generated destructor stub
}



void Widgets::init() {

	 /*Create tileview*/
	xTV = lv_tileview_create(lv_scr_act());
	lv_obj_set_scrollbar_mode(xTV,  LV_SCROLLBAR_MODE_OFF);

	initTile1();


	printf("NVSSetup\n");
	char s[PINLEN+5];
	size_t len = PINLEN + 5;

	NVSOnboard *nvs = NVSOnboard::getInstance();
	if (nvs->contains(PIN)){
		nvs_err_t e = nvs->get_str(PIN, s, &len);
		if ( e == NVS_OK){
			printf("Existing- %s\n", s);
		} else {
			printf("Can't read: %u\n",e);
		}
	}else {
		uint32_t d = get_rand_32() % 10000;
		printf("Rand is %u\n", d);
		sprintf(s,"PIN:%04u", d);
		nvs->set_str(PIN, s);
		nvs_err_t e = nvs->commit();
		if (e != NVS_OK){
			printf("Commit error %u\n", e);
		}
		printf("Created- %s\n", s);
	}

	strcpy(xMasterPin, s);
	pCmdPin = &xMasterPin[4];
}



void Widgets::initTile1() {

	/*Tile1: */
	xTile1 = lv_tileview_add_tile(xTV, 0, 0,  LV_DIR_ALL);


	lv_style_init(&xStyleTile);
	lv_style_set_bg_color(&xStyleTile, lv_color_hex(0x000000));
	lv_style_set_bg_opa(&xStyleTile, LV_OPA_COVER);
	//lv_obj_add_style(xTile1, &xStyleTile, 0);

	lv_style_init(&xLabelSt);
	lv_style_set_text_font(&xLabelSt, &lv_font_montserrat_32);
	lv_style_set_text_color(
			&xLabelSt,
			lv_color_make(0, 0x40, 0x40));


	pPinLbl = lv_label_create(xTile1);
	lv_label_set_long_mode(pPinLbl, LV_LABEL_LONG_WRAP);     /*Break the long lines*/
	lv_label_set_text(pPinLbl, "****");
	lv_obj_set_width(pPinLbl, 150);  /*Set smaller width to make the lines wrap*/
	lv_obj_set_style_text_align(pPinLbl, LV_TEXT_ALIGN_CENTER, 0);
	lv_obj_align(pPinLbl, LV_ALIGN_CENTER, 0, 0);
	lv_obj_add_style(pPinLbl , &xLabelSt,  LV_PART_MAIN);

	pPad = lv_btnmatrix_create(xTile1);
	lv_btnmatrix_set_map(pPad, Widgets::pBtnMap);
	lv_obj_align(pPad, LV_ALIGN_BOTTOM_LEFT, 0, 0);
	lv_obj_add_event_cb(pPad, clickEventCB, LV_EVENT_VALUE_CHANGED, this);


	pFoundLbl = lv_label_create(xTile1);
	lv_label_set_long_mode(pFoundLbl, LV_LABEL_LONG_WRAP);
	lv_label_set_text(pFoundLbl, "Guess Pin");
	lv_obj_set_width(pFoundLbl, 220);
	lv_obj_set_style_text_align(pFoundLbl, LV_TEXT_ALIGN_CENTER, 0);
	lv_obj_align(pFoundLbl, LV_ALIGN_TOP_LEFT, 0, 0);
	lv_obj_add_style(pFoundLbl , &xLabelSt,  LV_PART_MAIN);

}

void Widgets::clickEventCB(lv_event_t * e){

	printf("Clicked\n");

	Widgets * obj = (Widgets *) e->user_data;

	obj->clickEventHandler(e);
}

void Widgets::clickEventHandler(lv_event_t * e){
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t * obj = lv_event_get_target(e);
	if(code == LV_EVENT_VALUE_CHANGED) {
		uint32_t id = lv_btnmatrix_get_selected_btn(obj);
		const char * txt = lv_btnmatrix_get_btn_text(obj, id);

		if (strcmp(txt, "DEL")==0){
			if (strlen(xPin) > 0){
				xPin[strlen(xPin)-1] = 0;
			}
		} else if (strcmp(txt, "GO")==0){
				printf("Go\n");
				if (strcmp(xPin, pCmdPin) == 0){
					lv_label_set_text(pFoundLbl, "FOUND IT");
				} else {
					lv_label_set_text(pFoundLbl, "WRONG");
				}
		} else {
			if (strlen(xPin) < PINLEN){
				xPin[strlen(xPin)] = txt[0];
				xPin[strlen(xPin)+1] = 0;
			}
		}
		lv_label_set_text(pPinLbl, xPin);
		printf("%s was pressed\n", txt);
	}
}

