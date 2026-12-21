#include <NTPClient.h>
#include <WiFi.h>
#include <Adafruit_NeoPixel.h>
#include <Adafruit_GFX.h>
#include <Adafruit_NeoMatrix.h>

#include <WiFiUdp.h>

Adafruit_NeoMatrix matrix = Adafruit_NeoMatrix(16, 32, 21, //this configures the matrix
  NEO_MATRIX_TOP     + NEO_MATRIX_RIGHT + //width, height, pin
  NEO_MATRIX_COLUMNS + NEO_MATRIX_ZIGZAG,
  NEO_GRB            + NEO_KHZ800);


// Replace with your network credentials
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

WiFiUDP ntpUDP;

// You can specify the time server pool and the offset, (in seconds)
// additionally you can specify the update interval (in milliseconds).
NTPClient timeClient(ntpUDP, "europe.pool.ntp.org", 3600, 60000);

int LastMinute = 0;

// '0', 7x15px
const unsigned char num0 [] PROGMEM = {
	0x7c, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x00, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x7c
};
// '1', 7x15px
const unsigned char num1 [] PROGMEM = {
	0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x00
};
// '2', 7x15px
const unsigned char num2 [] PROGMEM = {
	0x7c, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x7c, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x7c
};
// '3', 7x15px
const unsigned char num3 [] PROGMEM = {
	0x7c, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x7c, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x7c
};
// '4', 7x15px
const unsigned char num4 [] PROGMEM = {
	0x00, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x7c, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x00
};
// '5', 7x15px
const unsigned char num5 [] PROGMEM = {
	0x7c, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x7c, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x7c
};
// '6', 7x15px
const unsigned char num6 [] PROGMEM = {
	0x7c, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x7c, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x7c
};
// '7', 7x15px
const unsigned char num7 [] PROGMEM = {
	0x7c, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x00
};
// '8', 7x15px
const unsigned char num8 [] PROGMEM = {
	0x7c, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x7c, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x7c
};
// '9', 7x15px
const unsigned char num9 [] PROGMEM = {
	0x7c, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x7c, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x7c
};

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);

  while ( WiFi.status() != WL_CONNECTED ) {
    delay ( 500 );
    Serial.print ( "." );
  }

  timeClient.begin();
}


void TimeUpdate(){
  if(timeClient.getMinutes() != LastMinute){
    int hour1 = timeClient.getHours() /10%10;
    BitmapUpdate(hour1, 0);
    int hour2 = timeClient.getHours() % 10;
    BitmapUpdate(hour2, 1);

    int minute1 = timeClient.getMinutes() /10%10;
    BitmapUpdate(minute1, 2);
    int minute2 = timeClient.getMinutes() % 10;
    BitmapUpdate(minute2, 3);
    matrix.show();
  }
  LastMinute = timeClient.getMinutes();
}
void BitmapUpdate(int number, int type){//number of the time + whether it's the first or second 
                                             // digit of hour/minute
  
  int x = 0;    //adjust the coortdinates of the bitmap on the matrix
  int y = 0;    

  if(type ==1){ //hour2
    x = 9;
  }
  else if(type ==2){ //minute1
    y = 17;
  }
  else if(type ==3){ //minute2
    x = 9;
    y = 17;
  }


  if(number == 0){    //updating the display
    matrix.drawBitmap(x, y, num0, 7, 15, matrix.Color(255, 255, 255));
  }
  else if(number == 1){
    matrix.drawBitmap(x, y, num1, 7, 15, matrix.Color(255, 255, 255));
  }
  else if(number == 2){
    matrix.drawBitmap(x, y, num2, 7, 15, matrix.Color(255, 255, 255));
  }
  else if(number == 3){
    matrix.drawBitmap(x, y, num3, 7, 15, matrix.Color(255, 255, 255));
  }
  else if(number == 4){
    matrix.drawBitmap(x, y, num4, 7, 15, matrix.Color(255, 255, 255));
  }
  else if(number ==5){
    matrix.drawBitmap(x,y,num5 ,7 ,15 ,matrix.Color(255 ,255 ,255));
  }
  else if(number ==6){
    matrix.drawBitmap(x,y,num6 ,7 ,15 ,matrix.Color(255 ,255 ,255));
  }
  else if(number ==7){
    matrix.drawBitmap(x,y,num7 ,7 ,15 ,matrix.Color(255 ,255 ,255));
  }
  else if(number ==8){
    matrix.drawBitmap(x,y,num8 ,7 ,15 ,matrix.Color(255 ,255 ,255));
  }
  else if(number ==9){
    matrix.drawBitmap(x,y,num9 ,7 ,15 ,matrix.Color(255 ,255 ,255));
  }
}

void loop() {
  timeClient.update();
  Serial.println(timeClient.getFormattedTime());
  TimeUpdate();
  delay(1000);
}

