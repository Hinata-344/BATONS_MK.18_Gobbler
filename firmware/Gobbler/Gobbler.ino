#if defined(ESP32)
#include <WiFi.h>
#elif defined(ESP8266)
#include <ESP8266WiFi.h>
#endif
#include <ESP_Line_Notify.h>
// Wi-Fi設定(ご自宅のWi-Fi環境のSSID&パスワード)
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
LineNotifyClient line;

//HUSKYLENS
#include "HUSKYLENS.h"
HUSKYLENS huskylens;
const int HUSKY_WIDTH = 320;
const int HUSKY_HIGHT = 240;
HUSKYLENSResult huskyResult;
//HUSKYLENS green line >> SDA; blue line >> SCL
void printResult(HUSKYLENSResult result);
const int HUSKY_ON = 25;


//HC-SR04
const int FRONT_TRIG_PIN = 33;
const int FRONT_ECHO_PIN = 35;
float frontDuration = 0;  // 計測した時間
float frontDistance = 0;  // 距離
const float OPEN_DIS = 10.0;

const int IN_TRIG_PIN = 32;
const int IN_ECHO_PIN = 34;
float inDuration = 0;  // 計測した時間
float inDistance = 0;  // 距離
const float IN_DIS = 7.0;

//Stepper
#include <Stepper.h>
const int STEPPER_PIN1 = 12;  //青
const int STEPPER_PIN2 = 14;  //ピンク
const int STEPPER_PIN3 = 27;  //黄
const int STEPPER_PIN4 = 26;  //オレンジ
const int STEP_COUNT = 2048;  //回数

//なぜか下のメソッドは1,3,2,4となってる
Stepper myStepper(STEP_COUNT, STEPPER_PIN1, STEPPER_PIN3, STEPPER_PIN2, STEPPER_PIN4);
const int rotationSteps = 1000;  //2048で360度
bool lidState = false;           //true:開いている false:閉まっている
int biging = 0;                  //0:何もなし　1:opening 2:wait 3:closing
int nowSteps;
float WaitMillis;

//SW
const int LID_SW_PIN = 13;
const int SLID_SW_ROCK = 18;
const int SLID_SW_WATCH = 19;

//LED
const int RGB_G_PIN = 16;
const int RGB_R_PIN = 17;
const int RGB_B_PIN = 5;

//Buzzer
const int BUZZER_PIN = 23;

//Groval Var
enum Mode {
  TRUSHBOX,
  WATCHER,
  ROCKER,
};
Mode mode = TRUSHBOX;





void setup() {
  Serial.begin(9600);  // シリアルモニタの開始

  //LINE Init
  float startMillis = millis();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED && startMillis - millis() < 5000) {
    delay(200);
  }
  if (startMillis - millis() <= 5000) {
  }
  // LINEトークンの入力
  line.token = "YOUR_LINE_TOKEN";
  delay(200);
  line.message = "I'm Gobbler!";
  LineNotifySendingResult result = LineNotify.send(line);


  //HUSKYLENS init
  // Wire.begin(21, 22);
  // while (!huskylens.begin(Wire)) {
  //   Serial.println(F("Begin failed!"));
  //   Serial.println(F("1.Please recheck the \"Protocol Type\" in HUSKYLENS (General Settings>>Protocol Type>>I2C)"));
  //   Serial.println(F("2.Please recheck the connection."));
  //   delay(100);
  // }
  // huskylens.writeAlgorithm(ALGORITHM_FACE_RECOGNITION);  //Switch the

  pinMode(HUSKY_ON, OUTPUT);
  digitalWrite(HUSKY_ON, LOW);

  //HC-SR04 init
  pinMode(FRONT_ECHO_PIN, INPUT);   // エコーピンを入力に
  pinMode(FRONT_TRIG_PIN, OUTPUT);  // トリガーピンを出力に
  pinMode(IN_ECHO_PIN, INPUT);      // エコーピンを入力に
  pinMode(IN_TRIG_PIN, OUTPUT);     // トリガーピンを出力に

  //Stepper init
  myStepper.setSpeed(15);         // 1分間当たりの回転数を設定(rpm)
  pinMode(STEPPER_PIN1, OUTPUT);  // デジタルピンを出力に設定
  pinMode(STEPPER_PIN2, OUTPUT);
  pinMode(STEPPER_PIN3, OUTPUT);
  pinMode(STEPPER_PIN4, OUTPUT);

  //SW init
  pinMode(LID_SW_PIN, INPUT_PULLUP);
  pinMode(SLID_SW_ROCK, INPUT_PULLUP);
  pinMode(SLID_SW_WATCH, INPUT_PULLUP);

  //LED init
  // pinMode(RGB_G_PIN, OUTPUT);  //HIGHでLOW
  // pinMode(RGB_R_PIN, OUTPUT);  //HIGHでLOW
  // pinMode(RGB_B_PIN, OUTPUT);  //HIGHでLOW
  for (int i; i < 255; i += 2) {
    analogWrite(RGB_G_PIN, 255);
    analogWrite(RGB_R_PIN, 255);
    analogWrite(RGB_B_PIN, 255 - i);
    delay(2);
  }
  delay(200);
  for (int i; i < 255; i += 2) {
    analogWrite(RGB_G_PIN, 255);
    analogWrite(RGB_R_PIN, 255);
    analogWrite(RGB_B_PIN, i);
    delay(2);
  }

  analogWrite(RGB_B_PIN, 255);
  analogWrite(RGB_G_PIN, 255);
  analogWrite(RGB_R_PIN, 255);
  // delay(1000);
  // tone(BUZZER_PIN, 165, 150);
  // delay(200);
}

void loop() {

  //----------Mode変更----------//
  if (digitalRead(SLID_SW_WATCH) == LOW) {
    if (mode != WATCHER) {
      if (digitalRead(SLID_SW_ROCK) != LOW) {
        Wire.endTransmission();
        digitalWrite(HUSKY_ON, LOW);
      }
      mode = WATCHER;
      line.message = "モードをWatcherに変更";
      LineNotifySendingResult result = LineNotify.send(line);
      tone(BUZZER_PIN, 165, 150);
      delay(200);
    }
  } else if (digitalRead(SLID_SW_ROCK) == LOW) {
    if (mode != ROCKER) {
      digitalWrite(HUSKY_ON, HIGH);
      delay(500);
      //HUSKYLENS init
      Wire.begin(21, 22);
      while (!huskylens.begin(Wire)) {
        delay(100);
      }
      huskylens.writeAlgorithm(ALGORITHM_FACE_RECOGNITION);  //Switch the

      mode = ROCKER;
      line.message = "モードをRockerに変更";
      LineNotifySendingResult result = LineNotify.send(line);
      tone(BUZZER_PIN, 165, 150);
      delay(200);
    }
  }
  if (digitalRead(SLID_SW_WATCH) != LOW && digitalRead(SLID_SW_ROCK) != LOW) {
    if (mode != TRUSHBOX) {
      if (digitalRead(SLID_SW_ROCK) != LOW) {
        Wire.endTransmission();
        digitalWrite(HUSKY_ON, LOW);
      }
      mode = TRUSHBOX;
      line.message = "モードをTrushboxに変更";
      LineNotifySendingResult result = LineNotify.send(line);
      tone(BUZZER_PIN, 165, 150);
      delay(200);
    }
  }



  //----------Mode対応----------//
  if (mode == TRUSHBOX) {
    if (biging == 0) {
      float dis = readHC(true);
      if (dis <= OPEN_DIS && dis != 0) {
        biging = 1;
        analogWrite(RGB_G_PIN, 255);
        analogWrite(RGB_R_PIN, 0);
        analogWrite(RGB_B_PIN, 255);
      }
    }
  } else if (mode == WATCHER) {
    analogWrite(RGB_G_PIN, 0);
    analogWrite(RGB_R_PIN, 0);
    analogWrite(RGB_B_PIN, 0);
    float dis = readHC(true);
    if (dis <= 50 && dis != 0) {
      line.message = "動きを検知";
      LineNotifySendingResult result = LineNotify.send(line);
      delay(500);
    }
  } else if (mode == ROCKER) {
    if (biging == 0) {
      returnResult();
      if (huskyResult.command == COMMAND_RETURN_BLOCK) {
        if (huskyResult.ID == 1) {
          analogWrite(RGB_G_PIN, 0);
          analogWrite(RGB_R_PIN, 255);
          analogWrite(RGB_B_PIN, 255);
          biging = 1;
          tone(BUZZER_PIN, 292, 100);
          delay(200);
          tone(BUZZER_PIN, 330, 100);
          line.message = "あなたと思われる人物がロックを解除しました。";
          LineNotifySendingResult result = LineNotify.send(line);
        } else {
          analogWrite(RGB_G_PIN, 255);
          analogWrite(RGB_R_PIN, 0);
          analogWrite(RGB_B_PIN, 255);
          tone(BUZZER_PIN, 262, 600);
          delay(600);
          line.message = "誰かがロックを解除しようとしています。";
          LineNotifySendingResult result = LineNotify.send(line);
        }
      }
    }
  }


  if (biging == 1) {
    if (-rotationSteps <= nowSteps) {
      myStepper.step(-15);  // 360°回転させる(2048ステップ)
      nowSteps -= 15;
    } else {
      digitalWrite(STEPPER_PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
      digitalWrite(STEPPER_PIN2, LOW);
      digitalWrite(STEPPER_PIN3, LOW);
      digitalWrite(STEPPER_PIN4, LOW);
      biging = 2;
      nowSteps = 0;
      WaitMillis = millis();
      lidState = true;
    }
  }
  if (biging == 2) {
    const int WAIT_M_TH = 5000;
    if (millis() - WaitMillis <= WAIT_M_TH) {
      delay(10);
    } else {
      biging = 3;
      nowSteps = 0;
      lidState = false;
    }
  }
  if (biging == 3) {
    if (rotationSteps >= nowSteps) {
      myStepper.step(15);  // 360°回転させる(2048ステップ)
      nowSteps += 15;
    } else {
      digitalWrite(STEPPER_PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
      digitalWrite(STEPPER_PIN2, LOW);
      digitalWrite(STEPPER_PIN3, LOW);
      digitalWrite(STEPPER_PIN4, LOW);
      biging = 0;
      nowSteps = 0;

      for (int i; i < 255; i += 2) {
        analogWrite(RGB_G_PIN, 255);
        analogWrite(RGB_R_PIN, i);
        analogWrite(RGB_B_PIN, 255 - i);
        delay(1);
      }
      delay(200);
      for (int i; i < 255; i += 2) {
        analogWrite(RGB_G_PIN, 255);
        analogWrite(RGB_R_PIN, 255);
        analogWrite(RGB_B_PIN, i);
        delay(1);
      }

      analogWrite(RGB_G_PIN, 255);
      analogWrite(RGB_R_PIN, 255);
      analogWrite(RGB_B_PIN, 255);
      delay(100);
    }
  }
  if (lidState) {
    float dis = readHC(false);
    if (dis <= IN_DIS && dis != 0) {
      for (int i; i < 255; i += 2) {
        analogWrite(RGB_G_PIN, 255 - i);
        analogWrite(RGB_R_PIN, i);
        analogWrite(RGB_B_PIN, 255);
        delay(1);
      }
      for (int i; i < 255; i += 2) {
        analogWrite(RGB_G_PIN, i);
        analogWrite(RGB_R_PIN, 255 - i);
        analogWrite(RGB_B_PIN, 255);
        delay(1);
      }
    }
    WaitMillis += 10;
  }

  delay(1);
}

float readHC(bool isFront) {
  if (isFront) {
    digitalWrite(FRONT_TRIG_PIN, LOW);  // 計測前に一旦トリガーピンをLowに
    delayMicroseconds(2);
    digitalWrite(FRONT_TRIG_PIN, HIGH);  // トリガーピンを10μsの時間だけHighに
    delayMicroseconds(10);
    digitalWrite(FRONT_TRIG_PIN, LOW);
    frontDuration = pulseIn(FRONT_ECHO_PIN, HIGH);        // エコーピンからの入力
    frontDuration = frontDuration / 2;                    // 距離を1/2に
    frontDistance = frontDuration * 340 * 100 / 1000000;  // 音速を掛けて単位をcmに
    if (frontDistance >= 400 || frontDistance <= 2) {     // センサーの測定範囲外の処理
      // Serial.println("距離 = 測定範囲外");
      return 0;
    } else {
      // Serial.print("距離 ");  // シリアルモニタに距離を表示させる
      // Serial.print(frontDistance);
      // Serial.println(" cm");
      return frontDistance;
    }
  } else {
    digitalWrite(IN_TRIG_PIN, LOW);  // 計測前に一旦トリガーピンをLowに
    delayMicroseconds(2);
    digitalWrite(IN_TRIG_PIN, HIGH);  // トリガーピンを10μsの時間だけHighに
    delayMicroseconds(10);
    digitalWrite(IN_TRIG_PIN, LOW);
    inDuration = pulseIn(IN_ECHO_PIN, HIGH);        // エコーピンからの入力
    inDuration = inDuration / 2;                    // 距離を1/2に
    inDistance = inDuration * 340 * 100 / 1000000;  // 音速を掛けて単位をcmに
    if (inDistance >= 400 || inDistance <= 2) {     // センサーの測定範囲外の処理
      // Serial.println("距離 = 測定範囲外");
      return 0;
    } else {
      // Serial.print("距離 ");  // シリアルモニタに距離を表示させる
      // Serial.print(inDistance);
      // Serial.println(" cm");
      return inDistance;
    }
  }
}

void toggleLid(bool isOpen) {
  if (isOpen) {
    myStepper.step(-rotationSteps);   // 360°回転させる(2048ステップ)
    digitalWrite(STEPPER_PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
    digitalWrite(STEPPER_PIN2, LOW);
    digitalWrite(STEPPER_PIN3, LOW);
    digitalWrite(STEPPER_PIN4, LOW);
  } else {
    myStepper.step(rotationSteps);    // 360°回転させる(2048ステップ)
    digitalWrite(STEPPER_PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
    digitalWrite(STEPPER_PIN2, LOW);
    digitalWrite(STEPPER_PIN3, LOW);
    digitalWrite(STEPPER_PIN4, LOW);
  }
}

void blink(int r, int g, int b) {
  for (int i; i < 255; i += 2) {
    analogWrite(RGB_G_PIN, 255 - g);
    analogWrite(RGB_R_PIN, 255 - r);
    analogWrite(RGB_B_PIN, 255 - b);
    delay(1);
  }
  for (int i; i < 255; i += 2) {
    analogWrite(RGB_G_PIN, 255);
    analogWrite(RGB_R_PIN, 255);
    analogWrite(RGB_B_PIN, 255);
    delay(1);
  }
}

HUSKYLENSResult returnResult() {
  //フェイストラッキング
  if (!huskylens.request()) Serial.println(F("Fail to request data from HUSKYLENS, recheck the connection!"));
  else if (!huskylens.available()) {
  } else {
    // Serial.println(F("###########"));
    while (huskylens.available()) {
      huskyResult = huskylens.read();
      // printResult(huskyResult);
      return huskyResult;
    }
  }
}

void printResult(HUSKYLENSResult result) {
  if (result.command == COMMAND_RETURN_BLOCK) {
    Serial.println(String() + F("Block:xCenter=") + result.xCenter + F(",yCenter=") + result.yCenter + F(",width=") + result.width + F(",height=") + result.height + F(",ID=") + result.ID);
  } else if (result.command == COMMAND_RETURN_ARROW) {
    Serial.println(String() + F("Arrow:xOrigin=") + result.xOrigin + F(",yOrigin=") + result.yOrigin + F(",xTarget=") + result.xTarget + F(",yTarget=") + result.yTarget + F(",ID=") + result.ID);
  } else {
    Serial.println("Object unknown!");
  }
}
