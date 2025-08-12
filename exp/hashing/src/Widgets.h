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
#include <wolfssl/wolfcrypt/sha256.h>

#define PINLEN 		4
#define SALTLEN 	8
#define BUFLEN 		256

#define HASH 	"HASH"
#define SALT 	"SALT"

class Widgets {
public:
	Widgets();
	virtual ~Widgets();

	void init();

	static void clickEventCB(lv_event_t * event);
	void clickEventHandler(lv_event_t * event);


private:

	void initTile1();

	void hashPin(const char *pin,  uint8_t *hash) ;
	void genSalt();
	void dumpBytes(uint8_t * bytes, size_t len,const char *name = NULL);

	void bytes2Hex(char * target, const uint8_t * bytes, size_t len, const char * prefix = "");

	void hex2Bytes(uint8_t * target, const char * bytes, size_t len, const char * prefix = "");

	lv_obj_t *xTV;
	lv_obj_t *xTile1;
	lv_style_t xStyleTile;
	lv_style_t xLabelSt;

	lv_obj_t * pPinLbl;
	lv_obj_t * pFoundLbl;
	lv_obj_t * pPad ;

	static const char * pBtnMap[] ;

	char xPin[PINLEN + 2];

	uint8_t  xPinHash[SHA256_DIGEST_SIZE];
	uint8_t xSalt[SALTLEN];

};

#endif /* EXP_LVGLDASHBOARD_SRC_WIDGETS_H_ */
