#include <DHT.h>
#include <OneWire.h>

const int LED1 = 13;
const int LED2 = 12;
const int LED3 = 11;
const int LED4 = 10;

const int SDI = 8;
const int CLK = 7;
const int LCH = 4;

const int TRIG_PIN = 6;
const int ECHO_PIN = 9;

DHT dht(5, 11);          //温湿センサ
int g_TEST_counter = 0;  //機能テスト用、カウントアップして測定結果視覚化。　　　////todo;最後に消す

void Seg_choice(uint8_t dig, uint8_t num);              //引数digに対応するセグメントLedに、numの値を送信する。
long ultrasonic_sensor_activation();                    //超音波センサが測定を行い、結果を返す
void TEST_ultrasonic_sensor_judg(long sensor_results);  //機能テスト用、計測の結果を判定する。　　　　　　　　　////todo;最後に消す

//７セグLedを点灯させるにあたっての値
const uint8_t digi[] = {
  0xEF,  // 0セグ　一番右
  0xDF,  // 1セグ
  0xBF,  // 2セグ
  0x7F,  // 3セグ
  0xff   // 消灯コマンド
};


const uint8_t nump[] = {
  0xFC,  // 0
  0x60,  // 1
  0xDA,  // 2
  0xF2,  // 3
  0x66,  // 4
  0xB6,  // 5
  0xBE,  // 6
  0xE4,  // 7
  0xFE,  // 8
  0xF6,  // 9
  0xFF   //消灯コマンド　10
};


void setup() {
  Serial.begin(9600);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);

  digitalWrite(LED1, HIGH);
  digitalWrite(LED2, HIGH);
  digitalWrite(LED3, HIGH);
  digitalWrite(LED4, HIGH);

  pinMode(SDI, OUTPUT);
  pinMode(CLK, OUTPUT);
  pinMode(LCH, OUTPUT);

  pinMode(ECHO_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);

  dht.begin();
}

void loop() {
  long sensor_results = 0;
  Seg_choice(0, g_TEST_counter);
  sensor_results = ultrasonic_sensor_activation();
  Serial.println(sensor_results);
  TEST_ultrasonic_sensor_judg(sensor_results);  /////////////////////////////////
}

void Seg_choice(uint8_t dig, uint8_t num) {
  digitalWrite(LCH, LOW);
  shiftOut(SDI, CLK, LSBFIRST, nump[num]);
  shiftOut(SDI, CLK, LSBFIRST, digi[dig]);
  digitalWrite(LCH, HIGH);
}


/*void function_branch() {
  if (Serial.available() > 1) {
    int branch = Serial.read();
    action_select(branch);
  }
}*/

long ultrasonic_sensor_activation() {
  digitalWrite(TRIG_PIN, HIGH);
  delay(10);
  Serial.print("check\n");
  digitalWrite(TRIG_PIN, LOW);
  return pulseIn(ECHO_PIN, HIGH);
}

void TEST_ultrasonic_sensor_judg(long sensor_results) {
  float results = 0;
  static bool base = false;
  static float base_distance = 0;
  static bool  I_GOT_YOU = false;

  results = (sensor_results * 0.0343) / 2.0;

  if (!base) {
    if (results > 0) {
      base_distance = results;
      base = true;
      Serial.print("test\n");
      Serial.print("base_distance = ");
      Serial.println(base_distance);
    }
  } 
  else {
    if ((base_distance - results ) > 10 && !I_GOT_YOU) {
      g_TEST_counter = g_TEST_counter + 1;
      Serial.print("good\n");
      I_GOT_YOU = true;
    }
    else if(abs(base_distance - results) <= 1){
      I_GOT_YOU = false;
    }
  }
}
