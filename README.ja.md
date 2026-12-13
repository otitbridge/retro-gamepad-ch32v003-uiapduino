# UIAPduinoで使うファミコン・SFC・N64・Wiiクラシック・ゲームキューブ有線USBゲームパッド

[English](README.md)

UIAPduino V1.4を使って、ファミコン（1P・2P）、SNES（スーパーファミコン／SFC）、N64、Wiiクラシック、ゲームキューブの各コントローラーでiPhoneのDeltaを操作できます。各版のファームウェアはUSBゲームパッド専用です。コントローラーに合うBINを選び、基板に書き込みます。ファミコン版はプレビューです。

**SFC・N64版 v2.1.0** はSFC・N64両方のビルド済みBINを同梱しています。各基板が固有のUSBシリアル番号を生成します。初回は基板のRESETを使用し、次回からはA＋B＋STARTを押したままMacへUSB接続して更新できます。[配布ZIP](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/download/v2.1.0/uiap-gamepads-v2.1.0.zip)・[SFCの配線と導入](docs/getting-started-sfc.md)・[N64の配線と導入](docs/getting-started-n64.md)

**Wiiクラシック版 v2.2.0** は、Wii専用の初回導入・更新用BINを同梱しています。[Wii版の配布ZIP](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/download/v2.2.0/uiap-wii-classic-wired-v2.2.0.zip)・[Wii版の配線と導入](docs/getting-started-wii.md)

**ファミコン版 v2.3.0（プレビュー）** は、1P・2Pそれぞれの初回導入用・更新用BINを用意しています。初回は基板のRESETを使います。更新操作は1PがA＋B＋START、2PがA＋Bで、1Pの更新操作は実機確認待ちです。[ファミコン版の配布ページ](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.3.0)・[ファミコン版の配線と導入](docs/getting-started-famicom.md)

**ゲームキューブ版 v2.4.0** は、両スティック、L・Rのアナログ入力、A＋B＋STARTでのUSB更新に対応します。[ゲームキューブ版の配布ページ](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.4.0)・[配線と導入](docs/getting-started-gamecube.md)

## コントローラーの入力をブラウザで確認する

SFC版では赤いAを押して離すと、図で押下と解放を確認できます。十字キーを含む12入力に対応しています。[SFCゲームパッド入力テストを開く](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/sfc/)

ゲームパッド版を接続したiPhoneのSafariでテスト画面を開き、青いAボタンを押して離します。N64の図でボタンの押下と解放を、3Dスティックの位置とX・Yの数値で傾きを確認できます。[N64入力テストを開く](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/n64/)

Wiiクラシック版では、左右スティックと14入力を確認できます。[Wii入力テスト](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/wii/)・[Wii版の導入と更新](docs/getting-started-wii.md)

ファミコン版では、1P・2Pのボタン入力と2Pのマイクの反応を確認できます。iPhoneのSafariで動作確認済みです。[ファミコン入力テストを開く](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/famicom/)

ゲームキューブ版では、12ボタン、メインスティックとCスティック、L・Rの押し込み量を確認できます。MacとiPhoneで公開ページを確認済みです。[ゲームキューブ入力テスト](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/gamecube/)

## 実機で確認したこと

- **v2.1.0の複数台接続**では、同じSFC版BINを書き込んだ2台とN64版1台をiPhoneが同時に検出し、DeltaでPlayer 1・2・3を独立して操作できました。[3台での検証記録](docs/validation.md)

- **SNES／SFCの更新対応版**は公開入力テスターで動作確認済みです。従来のゲームパッド版では、Macで12入力すべての押下と解放を確認しました。iPhoneのDeltaでは、GBAタイトルで十字キーとA・Bが動作しました。SNESタイトルでのX・Y・L・R・SELECT・STARTの確認は保留です。[SNES版の検証記録](docs/development/gamepad-powera.md)
- **N64の更新対応版**はiPhoneのDeltaで『マリオカート64』と『スマブラ』の実ゲームを確認しました。従来版では、iPhoneで14入力の押下・解放と、3Dスティックの浅い傾き・深い傾き・中央復帰を確認しました。DeltaのN64標準設定で『スマブラ』の攻撃、しゃがみ、Cボタン4方向でのジャンプ、STARTでの一時停止・再開を確認済みです。[N64版の検証記録](docs/development/n64-joybus.md)

- **Wiiクラシック版**は、iPhoneのDeltaで『スマブラ』の操作と、Safariの公開入力テストでの動作を確認しました。A＋B＋「＋」による試験版への書き換えと通常版への書き戻しも確認済みです。[Wii版の検証記録](docs/development/wii-classic-probe.md)
- **ファミコン版**は、1Pと2PにUIAPduinoを各1枚使い、同じiPhoneのDeltaでPlayer 1・Player 2を独立操作できました。2PのマイクはRetroArchでボタン入力として検出され、Nestopia UEでのゲーム内マイク動作は保留です。[ファミコン2Pの検証記録](docs/development/famicom-mic-probe.md)

## 旧版のSNES USBキーボード

旧版 `v1.0.0` は、SNESの12入力をUSB HIDキーボードのキーとして送ります。この版を使う場合は、リリースから `snes-controller-uiapduino-v1.0.0.zip` を取得してください。[v1.0.0をダウンロード](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v1.0.0)・[旧版の書き込み手順](releases/v1.0.0/README.md)・[キー割り当て](docs/sfc-keyboard.md#キー割り当て)

[資料の一覧](docs/publication.md)・[ライセンス](LICENSE)
