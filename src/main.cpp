
//ミニロボ用のプログラム

/*
  仕様

  ロボットの足回り
    差動二輪

  コントローラー
    PS4

  コントローラーの操作

  前進・後退 LスティックとRスティックでそれぞれのモーターの回転速度と向きを変える
  ラック昇降 R1,R2 QDDモーターの回転速度を変える、そのままで低速モード、◯ボタンで高速モード
  ハンドの操作 L1,L2

  今後のタスク
  ・ハンドの確認
  ・ライフ風船はさいごに作る(位置調整が可能なように)

  ・QDDのライブラリを作っておく←まだ不完全
  ・リミットスイッチのライブラリもできればつくっておく
*/


#include <Arduino.h>

#include <PS4Controller.h>

#include "cytron_dcmd.hpp"
#include "EDULITE_05.hpp"

//#include "esp_mac.h"

//ピン設定
constexpr int L_DIR_PIN = 18;
constexpr int L_PWM_PIN = 15;

constexpr int R_DIR_PIN = 21;
constexpr int R_PWM_PIN = 19;

constexpr int HAND_DIR_PIN = 27;
constexpr int HAND_PWM_PIN = 14;

constexpr int CAN_TX = 12;
constexpr int CAN_RX = 13;

//定数
constexpr int StickDeadZone = 20;

QDD_Motor QDD;

CytronDCMD L(L_PWM_PIN, L_DIR_PIN, 0); //左モーター
CytronDCMD R(R_PWM_PIN, R_DIR_PIN, 1); //右モーター
CytronDCMD Hand(HAND_PWM_PIN, HAND_DIR_PIN, 2); //風船割り用・他のロボットを掴む用の ロボットハンドのモーター

void HandHold(){
  Hand.run(25);//できれば角度・回転数制御をしたかった
}

void HandRelease(){
  Hand.run(-25);
}

void setup(){
  Serial.begin(115200);

  PS4.begin("08:B6:1F:ED:4B:0E");

  if(!QDD.begin(CAN_TX, CAN_RX)) Serial.println("QDDの初期化に失敗");

  QDD.setControlMode(QDD.Velocity);
  // トルク制限 [N·m]
  QDD.setTorqueLimitNm(6.0f);
  // 目標速度 [rad/s]
  QDD.setVelocityRadPerSec(0.0f);
  QDD.enable();

  L.begin();
  R.begin();
  Hand.begin();

  L.stop();
  R.stop();
  Hand.stop();

  //MACアドレスを調べる
  /*Serial.println("-----------------");
  uint8_t macBT[6];
  esp_read_mac(macBT, ESP_MAC_BT);
  Serial.printf("%02X:%02X:%02X:%02X:%02X:%02X\r\n", macBT[0], macBT[1], macBT[2], macBT[3], macBT[4], macBT[5]);
  */
}

bool lastPS = false, isStop = false;

void loop(){
  if(PS4.isConnected()){
    if(PS4.PSButton() && PS4.PSButton() != lastPS){
      isStop = !isStop;
    }
    lastPS = PS4.PSButton();

    if(isStop){
      L.stop();
      R.stop();
      Hand.stop();
      QDD.disable();
      PS4.setLed(255, 0, 0);

    }else{
      //ハンド操作
      if(PS4.L1()){
        HandHold();
      }else if(PS4.L2()){
        HandRelease();
      }else{
        Hand.stop();
      }

      //移動用
      if(abs(PS4.LStickY())<StickDeadZone){
        //デッドゾーン
        L.stop();
      }else if(abs(PS4.LStickY())>StickDeadZone){
        L.run(map(-PS4.LStickY(), -128, 127, -100, 100));
        Serial.println(PS4.LStickY());
        //-128~127
      }

      if(abs(PS4.RStickY())<StickDeadZone){
        //デッドゾーン
        R.stop();
      }else if(abs(PS4.RStickY())>StickDeadZone){
        R.run(map(PS4.RStickY(), -128, 127, -100, 100));
        Serial.println(PS4.RStickY());
      }

      //ラックの上下の操作
      if(PS4.R2()){
        QDD.setVelocityRadPerSec(PS4.Circle()?10.0f:1.0f);
      }else if(PS4.R1()){
        QDD.setVelocityRadPerSec(PS4.Circle()?-10.0f:-1.0f);
      }else{
        QDD.setVelocityRadPerSec(0.0f);
        //QDD.enable();
      }

      if(PS4.Triangle()){
        QDD.disable();
      }
      if(PS4.Square()){
        QDD.setControlMode(QDD.Velocity);
        // トルク制限 [N·m]
        QDD.setTorqueLimitNm(6.0f);
        // 目標速度 [rad/s]
        QDD.setVelocityRadPerSec(0.0f);
        QDD.enable();
      }
      
      PS4.setLed(0, 255, 0);
    }
    PS4.sendToController();

    
  }else{
    //コントローラーが接続されていないときは全てのモーターを停止させる
    QDD.setVelocityRadPerSec(0.0f);
    //QDD.disable();

    L.stop();
    R.stop();
    Hand.stop();
  }
}


