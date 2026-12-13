# ゲームキューブコントローラーの入力試験

## 構成

純正有線コントローラーをUIAPduino V1.4へ接続した。ロジック電源は3.3 V、Joybus DATAはD7（PC5）、DATAと3.3 Vの間に1 kΩを入れた。振動用5 Vは未接続。初回は配線に誤りがあり入力が届かなかった。修正後は診断版でUSB開始前後ともJoybus応答を確認した。[コントローラーの端子資料](https://osak.jp/hardware/gc-control_ja.html)

## 確認結果

- Macで全12デジタル入力と、メインスティック・Cスティックの全方向を確認した。L・Rは奥まで押したときのデジタル入力を送る。押し込み量のUSBアナログ出力は未実装。
- iPhoneのGameControllerProbeで `GameCube Wired` が拡張ゲームパッド1台として認識された。Aの押下・解放と、メインスティックが左スティック、Cスティックが右スティックに独立して届くことを確認した。
- 未補正版ではiPhoneに両スティックの全方向が届いたが、DeltaのN64版『スマブラ』ではメインの下でしゃがまず、Cスティックの右・下・左でジャンプしなかった。出力範囲を広げた比較版では、Deltaの割り当てを変更せずにこれらの操作が反応した。
- 中央補正版は、生の中心値128から±8カウントを中立にし、外側をUSBの全範囲に広げる。iPhone診断では、メイン右とC上が浅い位置と深い位置で異なる値を送り、両方の解放後は4軸とも約2.9秒間 `0` を維持した。Deltaでもメイン下のしゃがみとC右・下・左のジャンプを再確認した。

## 試験版の再現

| ビルド対象 | 用途 |
| --- | --- |
| `gamecube` | 配布候補。中央補正、L・Rアナログ出力、ボタン更新を有効にする |
| `gamecube-unscaled-trial` | スティック値をほぼそのまま送る比較元 |
| `gamecube-diag` | USB開始前後のJoybus応答を調べる診断版 |
| `gamecube-axis-trial` | 出力範囲と中央を補正した実機確認済みの試験版 |
| `gamecube-trigger-trial` | Brake／AcceleratorにL・Rの深さを送る比較版 |
| `gamecube-analog-trigger-trial` | iPhoneとDeltaで確認したL・Rアナログ比較版 |

```sh
bash scripts/build_n64_usb_update.sh gamecube-axis-trial
python3 scripts/flash_n64_usb_update.py install --controller gamecube-axis-trial
```

実機確認には基板のRESETで書き込み待機に入る手順を使った。

## A＋B＋STARTによるUSB更新

初回導入と更新非対応版からの移行では基板のRESETを使う。以降はGCのA＋B＋STARTだけを押したままMacにUSB接続し、約3秒保持して離す。Macに `UIAP Gamepad Update` が現れたら `python3 scripts/flash_n64_usb_update.py update --controller gamecube-axis-trial` で更新する。

実機では、ゲームパッド領域の未使用部分に識別データを加えた試験用BINを書き込み、再度同じ操作で通常版に戻した。両方とも実書き込みが発生し、2周目で対象セクタがすべて一致した。書き戻し後にUSBを通常接続し直し、Macで `GameCube Wired` の中立値とAの押下・解放を確認した。

## L・Rのアナログ出力

`gamecube-trigger-trial` は深さをHIDのBrake／Acceleratorとして各4ビットで送った。Macでは左右独立の中間値と奥押しのデジタル入力を確認した。iPhoneのGameControllerProbeにはデジタル入力の0・1だけが現れた。

`gamecube-analog-trigger-trial` はHID Button 7・8を各4ビットの段階値として宣言し、解放を0、奥押しを15で送る。iPhoneでは `GameCube Wired` が拡張ゲームパッド1台として認識され、左トリガーでは0.267・0.733、右トリガーでは0.667の中間値を記録した。左右とも奥押しで1、解放で0に戻り、片側の操作中は反対側が0だった。奥押しのクリックは同じトリガーの最大値として送る。

DeltaのN64標準設定で『スマブラ』を試したところ、L・Rのどちらもクリック前にガードが始まり、奥まで押し込んでもガードが継続した。この試験では、ガードの挙動が押し込み量によって段階的に変わるかは判定していない。

同じ比較版で、Aの攻撃、メインスティック下のしゃがみ、Cスティックのジャンプも引き続き動作した。

## ブラウザ入力テスター

GCの12デジタル入力の押下・解放、メインスティックとCスティックの位置、L・Rの押し込み量を表示する。MacとiPhoneのSafariで実機入力を確認した。MacではL・Rともブラウザの数値が0から約0.7まで増えた一方、バーの変化が見えないとの報告があった。同時取得したHIDログでは両側とも0〜11の段階値が届いた。公開ページではバーの変化が見えないとの報告があったため、各トリガーに専用の表示行を取り、入力値に比例して左端から幅が変わるSVGの長方形で表示する方式に変更した。[テスターのソース](../../_site/gamecube/index.html)


修正版の公開ページで、MacとiPhoneの両方でトリガーバーを含む動作に問題がないことを実機確認した。[公開入力テスター](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/gamecube/)

## 配布

実機確認済みのアナログトリガー比較版と同一のBINを v2.4.0 として配布する。[導入手順](../getting-started-gamecube.md)・[GitHub Releases](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.4.0)

## 残件

- 振動は保留。モーター用5 Vの給電条件を確認した後に振動出力とブラウザの試験ボタンを検討する。
