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
	char s[BUFLEN];
	size_t len = BUFLEN;

	NVSOnboard *nvs = NVSOnboard::getInstance();
	if (nvs->contains(HASH)){
		nvs_err_t e = nvs->get_str(HASH, s, &len);
		if ( e == NVS_OK){
			printf("Existing- %s\n", s);
			hex2Bytes(xPinHash,   s,  SHA256_DIGEST_SIZE, HASH);

			e = nvs->get_str(SALT, s, &len);
			if ( e == NVS_OK){
				printf("Existing- %s\n", s);
				hex2Bytes(xSalt,   s,  SALTLEN,  SALT);
				dumpBytes(xSalt, SALTLEN, SALT);
				dumpBytes(xPinHash, SHA256_DIGEST_SIZE, HASH);
			} else {
				printf("Can't read SALT: %u\n",e);
			}
		} else {
			printf("Can't read HASH: %u\n",e);
		}
	}else {
		uint32_t d = get_rand_32() % 10000;
		printf("Rand is %u\n", d);
		sprintf(s,"%04u", d);
		genSalt();
		hashPin(s, xPinHash);

		printf("Created PIN- %s\n", s);
		dumpBytes(xSalt, SALTLEN, SALT);
		dumpBytes(xPinHash, SHA256_DIGEST_SIZE, HASH);

		bytes2Hex(s, xSalt, SALTLEN, SALT);
		printf("%s\n", s);
		nvs->set_str(SALT, s);

		bytes2Hex(s, xPinHash, SHA256_DIGEST_SIZE, HASH);
		printf("%s\n", s);
		nvs->set_str(HASH, s);
		nvs_err_t e = nvs->commit();
		if (e != NVS_OK){
			printf("Commit error %u\n", e);
		}
		printf("Created PIN- %s\n", s);
	}

	//dumpBytes(xPinHash, SHA256_DIGEST_SIZE, HASH);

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

	//printf("Clicked\n");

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
				uint8_t  hash[SHA256_DIGEST_SIZE];
				hashPin(xPin,  hash) ;
				//dumpBytes(xPinHash, SHA256_DIGEST_SIZE, "Held:");
				//dumpBytes(hash, SHA256_DIGEST_SIZE, "Entd:");
				if (memcmp(hash, xPinHash, SHA256_DIGEST_SIZE) == 0){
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
		//printf("%s was pressed\n", txt);
	}
}




void Widgets::genSalt() {

	uint64_t d = get_rand_64();
	memcpy(xSalt, &d, SALTLEN);
}


void Widgets::hashPin(const char *pin,  uint8_t *hash) {
    //byte hash[SHA256_DIGEST_SIZE];

    Sha256 sha;
    wc_InitSha256(&sha);

    // First update with salt
    wc_Sha256Update(&sha, xSalt, SALTLEN);

    // Then update with data
    wc_Sha256Update(&sha, (const unsigned char *)pin, strlen(pin));

    // Finalize the hash
    wc_Sha256Final(&sha, hash);

    // Print the hash
    printf("Hash for: %s\n Salt: ", pin);
    for (int i = 0; i < SALTLEN; i++) {
    	printf("%02x", xSalt[i]);
    }
    printf("\nHash: ");
    for (int i = 0; i < SHA256_DIGEST_SIZE; i++) {
        if ((i%20 == 0)){
        	printf("\n");
        }
        printf("%02x", hash[i]);
    }
    printf("\n");

}

void Widgets::dumpBytes(uint8_t * bytes, size_t len, const char *name){
	if (name != NULL){
		printf("%s: ", name);
	}
	for (int i=0; i < len; i++){
		printf("%02X ", bytes[i]);
		if ((i>0) && (i%20 == 0)){
			printf("\n");
		}
	}
	printf("\n");
}


void Widgets::bytes2Hex(
		char * target,
		const uint8_t * bytes,
		size_t len,
		const char * prefix){
	if (prefix != NULL){
		strcpy(target, prefix);
	} else {
		strcpy(target, "");
	}
	int start = strlen(target);
	char *t = &target[start];
	for (int i=0; i < len; i++){
		sprintf(t, "%02X", bytes[i]);
		t = t + 2;
	}
}

void Widgets::hex2Bytes(
		uint8_t * target,
		const char * bytes,
		size_t len,
		const char * prefix ){

	char s[3] = {0, 0,0};
	int start;
	if (prefix == NULL){
		start = 0;
	} else {
		start = strlen(prefix);
	}
	const char *t = &bytes[start];

	for (int i=0; i < len; i++){
		memcpy(s, t, 2);
		uint8_t b = (uint8_t)strtol (s, NULL, 16);
		target[i] = b;
		t=&t[2];
	}
}

