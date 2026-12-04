# BATONS MK.18 — GOBBLER

手を近づけるとフタが開く、通知もする箱型ロボット。

<img src="images/main.jpg" width="420" alt="MK.18">

- 資料の日付: 2024-07-11
- 作者: 三好陽向 (Hinata Miyoshi)

## 概要

- 重量 514.47g
- 3モードをスライドスイッチで切り替え

| モード | 動き |
|---|---|
| Trushbox | 前方10cm以内を検知するとフタが自動開閉 |
| Watcher | 50cm以内の動きを検知して通知 |
| Rocker | HuskyLensの顔認識(ID 1)でロック解除。他人なら警告音と通知 |

> 通知に使っている LINE Notify は2025年3月末でサービス終了。通知機能は現状そのままでは動かないので、LINE Messaging API などへの置き換えが必要。

## ハードウェア

| 項目 | 内容 |
|---|---|
| マイコン | ESP32 |
| 超音波センサー(前) | Trig 33 / Echo 35 |
| 超音波センサー(中) | Trig 32 / Echo 34 |
| ステッピングモーター(フタ) | 12 / 14 / 27 / 26 |
| スイッチ | フタ 13 / ロック 18 / 観察 19 |
| RGB LED | R 17 / G 16 / B 5 |
| ブザー | 23 |
| HuskyLens | I2C 21 / 22、電源制御 25 |

## プログラム

- [`firmware/Gobbler/Gobbler.ino`](firmware/Gobbler/Gobbler.ino) — 本体プログラム

使用ライブラリ: WiFi, ESP_Line_Notify, HUSKYLENS, Stepper

再ビルドは未確認。

## ギャラリー

<img src="images/01.jpg" width="420">
<img src="images/02.jpg" width="420">
<img src="images/03.jpg" width="420">
<img src="images/04.jpg" width="420">
<img src="images/05.jpg" width="420">
<img src="images/06.jpg" width="420">

## 補足

- Wi-Fi と LINE トークンはダミー値。使うときは自分の値に置き換える(コミットしないこと)
- 3Dデータ `Gobbler_3Ddata.f3d` (約60MB) は未収録

## BATONSシリーズ

[MK.1](https://github.com/Hinata-344/BATONS_MK.1_FOS) / [MK.2](https://github.com/Hinata-344/BATONS_MK.2) / [MK.3](https://github.com/Hinata-344/BATONS_MK.3_MAICR) / [MK.4](https://github.com/Hinata-344/BATONS_MK.4_QWPR) / [MK.5](https://github.com/Hinata-344/BATONS_MK.5_Tricycle) / [MK.6](https://github.com/Hinata-344/BATONS_MK.6_QuickBlast) / [MK.7](https://github.com/Hinata-344/BATONS_MK.7_RhinoBike) / [MK.8](https://github.com/Hinata-344/BATONS_MK.8_BigLion) / [MK.9](https://github.com/Hinata-344/BATONS_MK.9_TankGun) / [MK.10](https://github.com/Hinata-344/BATONS_MK.10_WildRush) / [MK.11](https://github.com/Hinata-344/BATONS_MK.11_Diablo) / [MK.12](https://github.com/Hinata-344/BATONS_MK.12_Advance) / [MK.13](https://github.com/Hinata-344/BATONS_MK.13_TinyCompanion) / [MK.14](https://github.com/Hinata-344/BATONS_MK.14_Tony2) / [MK.15](https://github.com/Hinata-344/BATONS_MK.15_RollingShell) / [MK.16](https://github.com/Hinata-344/BATONS_MK.16_SparkleChaser) / [MK.17](https://github.com/Hinata-344/BATONS_MK.17_Beak) / **MK.18** / [MK.19](https://github.com/Hinata-344/BATONS_MK.19)
