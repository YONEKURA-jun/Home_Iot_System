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

const int PHYSICAL_ERROR = 255;

#define TEMP_HUM_PAC_DATA_SIZE 64
#define TEMP_HUM_PAC_DATA_STANDARD 8
#define DECIMAL_POINT 1

DHT dht(5, 11);          //温湿センサ
int g_TEST_counter = 0;  //機能テスト用、カウントアップして測定結果視覚化。　　　////todo;最後に消す

enum ORDER_ID {
  AIR_CON = 1,
  MOTION = 2,
};


void Seg_choice(uint8_t dig, uint8_t num);               //引数digに対応するセグメントLedに、numの値を送信する。
long ultrasonic_sensor_activation();                     //超音波センサが測定を行い、結果を返す
void function_branch();                                  //クライアントからの来る命令を受信する。
void action_select(int command);                         //受信した内容に基づき定めた関数を発動する。
void clean_Receive_Buff();                               //受信バッファのデータを全消去する。
void send_ultrasonic_sensor_param(long sensor_results);  //超音波センサによる計測の結果をホストに送信する。　　　　　　　　　
void temp_hum_sensor_send();                             //温湿センサによる計測の結果をホストに送信する。


void TEST_Seg_choice(uint8_t dig, uint8_t num);  //機能テスト用可視化                //todo;最後に消す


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
  TEST_Seg_choice(0, g_TEST_counter);
  function_branch();
}


//クライアントから来る命令を受信する。
void function_branch() {
  if (Serial.available() > 0) {
    int branch = Serial.read();
    action_select(branch);
  }
}

//受信した内容に基づき適した関数を発動する。
void action_select(int command) {
  long sensor_results = 0;

  switch (command) {
    case AIR_CON:
      temp_hum_sensor_send();
      break;

    case MOTION:
      sensor_results = ultrasonic_sensor_activation();
      send_ultrasonic_sensor_param(sensor_results);
      break;

    default:
      break;
  }

  clean_Receive_Buff();
}

//温湿センサによる計測の結果をホストに送信する。
void temp_hum_sensor_send() {
  char send_data_pac[TEMP_HUM_PAC_DATA_SIZE];
  char humid_str[TEMP_HUM_PAC_DATA_STANDARD];
  char temper_str[TEMP_HUM_PAC_DATA_STANDARD];

  float temper = dht.readTemperature();
  float humid = dht.readHumidity();

  dtostrf(humid, 0, DECIMAL_POINT, humid_str);
  dtostrf(temper, 0, DECIMAL_POINT, temper_str);

  snprintf(send_data_pac, sizeof(send_data_pac), "humid:%s-temper:%s", humid_str, temper_str);
  Serial.println(send_data_pac);
}


//超音波センサが測定を行い、結果を返す
long ultrasonic_sensor_activation() {
  digitalWrite(TRIG_PIN, HIGH);
  delay(10);
  digitalWrite(TRIG_PIN, LOW);
  return pulseIn(ECHO_PIN, HIGH);
}

//機能テスト用・計測結果可視化
void TEST_Seg_choice(uint8_t dig, uint8_t num) {
  digitalWrite(LCH, LOW);
  shiftOut(SDI, CLK, LSBFIRST, nump[num]);
  shiftOut(SDI, CLK, LSBFIRST, digi[dig]);
  digitalWrite(LCH, HIGH);
}
//計測の結果をホストに送信する。
void send_ultrasonic_sensor_param(long sensor_results) {
  uint8_t results = 0;
  static bool base = false;
  static uint8_t base_distance = 0;

  results = (sensor_results * 0.0343) / 2.0;  //㎝変換

  if (!base) {
    if (results > 0) {
      base_distance = results;
      base = true;
      Serial.write(base_distance);
    }
  } else if (results > 400) {
    Serial.write(PHYSICAL_ERROR);  //有効射程４M
  } else {
    Serial.write(results);
    if ((base_distance - results) >= 1) {
      g_TEST_counter = (g_TEST_counter + 1) % 10;
    }
  }
}

//受信データバッファを消去する。
void clean_Receive_Buff() {
  while (Serial.available() > 0) {
    Serial.read();
  }
}
