#include "gfx.h"
#include "src/gevent/gevent.h"
#include "src/gfx.h"
#include "src/gwin/gwin.h"
#include "src/gwin/gwin_button.h"
#include "src/gwin/gwin_widget.h"
#include <appdef.h>
#include "rtc.hpp"
#include "src/gfx_types.h"
#include <cstring>
#include <sdk/os/debug.h>
#include <sdk/os/lcd.h>
#include <stdexcept>
#include <string>

APP_NAME("ClockSet")
APP_AUTHOR("HopedCrown")
APP_DESCRIPTION("A Basic App that uses uGFX to set the RTC. Meant for use with HH3-Clock")
APP_VERSION("1.0.0")

void parseToRTC(char *weekdayText, char *monthText, char *dayText, char *hourText, char *minuteText, char *secondText, char *yearText) {
  uint8_t ticks = 0;
  uint8_t MM;
  uint8_t DD;
  uint8_t hh;
  uint8_t mm;
  uint8_t ss;
  uint16_t YY;
  uint8_t weekday;
  if (std::strstr("SUNDAY", weekdayText) != nullptr){
	// This is the one.
	// Sunday
	weekday = 0;
  } else if(std::strstr("MONDAY",weekdayText) != nullptr) {
	// Monday
	weekday = 1;
  } else if (std::strstr("TUESDAY",weekdayText)!=nullptr) {
	// Tuesday
	weekday = 2;
  } else if (std::strstr("WEDNESDAY",weekdayText) !=nullptr) {
	// Wednesday
	weekday = 3;
  } else if (std::strstr("THURSDAY",weekdayText)!=nullptr) {
	// Thursday
	weekday = 4;
  } else if (std::strstr("FRIDAY",weekdayText) != nullptr) {
	// Friday
	weekday = 5;
  } else if (std::strstr("SATURDAY",weekdayText) != nullptr) {
	// Saturday
	weekday = 6;
  } else {
	gfxDeinit();
	throw std::runtime_error("ERROR. INVALID WEEKDAY INPUT! Press clear to leave.");
  }

  // Weekday is confirmed, time for the rest.
  MM = static_cast<uint8_t>(std::stoi(monthText));
  DD = static_cast<uint8_t>(std::stoi(dayText));
  hh = static_cast<uint8_t>(std::stoi(hourText));
  mm = static_cast<uint8_t>(std::stoi(minuteText));
  ss = static_cast<uint8_t>(std::stoi(secondText));
  YY = static_cast<uint16_t>(std::stoi(yearText));

  regClearBit(RTC_START);
  regWrite(R64CNT,ticks);
  regWrite(RSECCNT,ss);
  regWrite(RMINCNT,mm);
  regWrite(RHRCNT,hh);
  regWrite(RWKCNT,weekday);
  regWrite(RDAYCNT,DD);
  regWrite(RMONCNT,MM);
  regWrite(RYRCNT,YY);
  regSetBit(RTC_START);
}

/*


	int sd=0x00; //second in bcd //bimary coded decimal
	int md=0x01; //minute in bcd
	int hd=0x00; //hour   in bcd
	int s;       //second //normal number
	int m;       //minute
	int h;       //hour
	int day=0x01;   //day   in bcd
	int month=0x06; //month in bcd
	int year=0x2021;  //year  in bcd
	int edit = -1;
	while(true){

		//read the rtc
		if(edit<0){
#ifndef PC
			sd = regRead(RSECCNT);
			md = regRead(RMINCNT);
			hd = regRead(RHRCNT);
			day	= regRead(RDAYCNT);
			month	= regRead(RMONCNT);
			year	= regRead(RYRCNT);
#endif
		}

		//convert bcd to normal numbers:
		s = (sd&0xf) + (((sd&0xf0)>>4)*10);
		m = (md&0xf) + (((md&0xf0)>>4)*10);
		h = (hd&0xf) + (((hd&0xf0)>>4)*10);
	
		//don't draw the clock while in edit mode
		//if(edit<0){
			fillScreen(color(0,0,0));
		
			//Example for line(x1,y1,x2,y2,color);
			//line(100,10,300,500,color(255,0,0));      //Use RGB color
		
			//draw the clock itself
			circle(160,160,150,color(255,255,255));
			//cheat for the minute things:
			//for(int i=0;i<60;i++)  hand(i, 6, color(0,0,0));
			for(int i=0;i<60;i+=5) hand(i,20, color(0,0,0));
			circle(160,160,140,color(128,128,128));
			line(160,10,160,20,color(0,0,0));
			
			//minutes
			hand(m, 6, color(0,0,0));
			//seconds
			hand(s, 2, color(255,0,0));
			//hours
			int h12 = ((h>=12)?(h-12):h)*5; //convert from 24h to 12h and multiply by 5
			int sx=sine(h12);
			sx = (sx>>2) + (sx>>1);
			int cx=cosine(h12);
			cx = (cx>>2) + (cx>>1);
			triangle(160-7,160-7,160+7,160+7,160+sx,160+cx,0,0);
			triangle(160-7,160+7,160+7,160-7,160+sx,160+cx,0,0);
			//the center of the clock
			circle(160,160, 10,color(  0,  0,  0));
		//}
	
		//draw the 7segment display
		square(8,328,304,30,color(100,100,100));
		uint16_t segcolor = color(255,255,255);
		int underlinex[] = {12,24, 42,54, 72,84, 120,132,144,156, 174,186, 204,216};
		//time
		segbyte(12   , 332, 2, 6, hd, segcolor);
		square(12+24,332+4,2,2,segcolor); square(12+24,332+10,2,2,segcolor);
		segbyte(12+30, 332, 2, 6, md, segcolor);
		square(12+54,332+4,2,2,segcolor); square(12+54,332+10,2,2,segcolor);
		segbyte(12+60, 332, 2, 6, sd, segcolor);
		//date
		segbyte4(120, 332, 2, 6, year, segcolor);
		square(120+48,330,2,20,segcolor);
		segbyte(120+54, 332, 2, 6, month, segcolor);
		square(120+78,330,2,20,segcolor);
		segbyte(120+84, 332, 2, 6, day, segcolor);
		//underline when in edit mode
		if(edit>=0)
			square(underlinex[edit],348,8,2,color(255,0,0));
	
		LCD_Refresh();
	
		uint32_t key1, key2;	//First create variables
		getKey(&key1, &key2);	//then read the keys
		if(testKey(key1, key2, KEY_EXE))
			break;
		if(testKey(key1, key2, KEY_CLEAR))
			break;
		if(testKey(key1, key2, KEY_LEFT))
			if(edit>0) edit--;
		if(testKey(key1, key2, KEY_RIGHT))
			if(edit<13) edit++;
		int inc = 0;
		if(testKey(key1, key2, KEY_UP))
			inc= 1;
		if(testKey(key1, key2, KEY_DOWN))
			inc=-1;
		if(inc){ //if up or down was pressed, increment or decrement the specific value
			if(edit==0)
				hd = bcdinc(hd, inc, 1, 2);
			if(edit==1)
				hd = bcdinc(hd, inc, 0, 9);
			if(edit==2)
				md = bcdinc(md, inc, 1, 5);
			if(edit==3)
				md = bcdinc(md, inc, 0, 9);
			if(edit==4)
				sd = bcdinc(sd, inc, 1, 5);
			if(edit==5)
				sd = bcdinc(sd, inc, 0, 9);
			if(edit==6)
				year = bcdinc(year, inc, 3, 9);
			if(edit==7)
				year = bcdinc(year, inc, 2, 9);
			if(edit==8)
				year = bcdinc(year, inc, 1, 9);
			if(edit==9)
				year = bcdinc(year, inc, 0, 9);
			if(edit==10)
				month = bcdinc(month, inc, 1, 1);
			if(edit==11)
				month = bcdinc(month, inc, 0, 9);
			if(edit==12)
				day = bcdinc(day, inc, 1, 3);
			if(edit==13)
				day = bcdinc(day, inc, 0, 9);
		}
		if(testKey(key1, key2, KEY_KEYBOARD)){
			edit=-1;
#ifndef PC
			regClearBit(RTC_START);
			regWrite(RSECCNT, sd);
			regWrite(RMINCNT, md);
			regWrite(RHRCNT,  hd);
			regWrite(RDAYCNT, day);
			regWrite(RMONCNT, month);
			regWrite(RYRCNT,  year);
			regSetBit(RTC_START);
#endif
		}
			inc=-1;
	}

}
*/
int main() {
  gfxInit();
  auto font = gdispOpenFont("*");
  gwinSetDefaultFont(font);
  gwinSetDefaultStyle(&WhiteWidgetStyle, gFalse);
  gdispClear(GFX_WHITE);
  GWidgetInit init;
  gwinWidgetClearInit(&init);
  init.g.height = 20;
  init.g.width = 20;
  init.g.x = 0;
  init.g.y = 0;
  init.g.show = gTrue;
  init.text = "Exit";
  auto button_exit = gwinButtonCreate(nullptr, &init);
  init.g.x = 20;
  init.g.y = 20;
  init.g.height = 40;
  init.g.width = 200;
  init.text = "Enter Weekday in CAPS.";
  GTexteditObject WKDTextEdit;
  gwinTexteditCreate(&WKDTextEdit, &init, 0);
  init.g.x = 20;
  init.g.y = 70;
  init.g.height = 40;
  init.g.width = 200;
  init.text = "Enter Month Number (0 for January, 11 for December)";
  GTexteditObject MNTTextEdit;
  gwinTexteditCreate(&MNTTextEdit, &init, 0);
  init.g.x = 20;
  init.g.y = 120;
  init.g.height = 40;
  init.g.width = 200;
  init.text = "Enter Date (monthday) number (0~31)";
  GTexteditObject MDTextEdit;
  gwinTexteditCreate(&MDTextEdit, &init, 0);
  init.g.x = 20;
  init.g.y = 170;
  init.g.height = 40;
  init.g.width = 200;
  init.text = "Enter Hour number (0~23)";
  GTexteditObject HRTextEdit;
  gwinTexteditCreate(&HRTextEdit, &init, 0);
  init.g.x = 20;
  init.g.y = 220;
  init.g.height = 40;
  init.g.width = 200;
  init.text = "Enter Minute number (0~59)";
  GTexteditObject mmTextEdit;
  gwinTexteditCreate(&mmTextEdit, &init, 0);
  init.g.x = 20;
  init.g.y = 270;
  init.g.height = 40;
  init.g.width = 200;
  init.text = "Enter Second number (0~59)";
  GTexteditObject ssTextEdit;
  gwinTexteditCreate(&ssTextEdit, &init, 0);
  init.g.x = 20;
  init.g.y = 320;
  init.g.height = 40;
  init.g.width = 200;
  init.text = "Enter Year number (0~9999)";
  GTexteditObject YRTextEdit;
  gwinTexteditCreate(&YRTextEdit, &init, 0);
	init.g.show = gTrue;
	init.g.x = 0;
	init.g.y = gdispGetHeight()*3/4;
	init.g.width = gdispGetWidth();
	init.g.height = gdispGetHeight()/4;
  
	auto ghKeyboard = gwinKeyboardCreate(0, &init);
  GListener listener;
  geventListenerInit(&listener);
  gwinAttachListener(&listener);
	geventAttachSource(&listener, gwinKeyboardGetEventSource(ghKeyboard), GLISTEN_KEYTRANSITIONS|GLISTEN_KEYUP);

  while (true) {
    auto event = geventEventWait(&listener, gDelayForever);
    switch (event->type) {
    case GEVENT_GWIN_BUTTON: {
      auto button_event = reinterpret_cast<GEventGWinButton *>(event);
      if (button_event->gwin == button_exit) {
		parseToRTC(WKDTextEdit.textBuffer, MNTTextEdit.textBuffer, MDTextEdit.textBuffer, HRTextEdit.textBuffer, mmTextEdit.textBuffer, ssTextEdit.textBuffer, YRTextEdit.textBuffer);
        gfxDeinit();
        return 0;
      }
    } break;
    }
  }
}