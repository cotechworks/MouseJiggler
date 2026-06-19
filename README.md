# MouseJiggler for Seeed XIAO RP2040

このプロジェクトは、Seeed XIAO RP2040 (Arduino core earlephilhower) を想定した簡易マウスジグラーです。

特徴
- 起動と同時にジグラーモードに入る
- ランダムに上下左右の4方向のいずれかに、数ピクセル移動する

注意
- ボードが USB HID マウスをサポートしている必要があります（XIAO RP2040 はサポートしています）
- ビルドには PlatformIO を推奨します。ローカルに pio がインストールされている必要があります。

ビルド & 書き込み
1. PlatformIO がインストールされていることを確認します（https://platformio.org）。
2. このリポジトリのルートで次を実行します:

```powershell
pio run -e seeed_xiao_rp2040 -t upload
```

3. ボードを接続すると、起動後すぐにマウスがランダムに数ピクセル動きます。

カスタマイズ
- `src/main.cpp` の `MOVE_INTERVAL_MS` と `MOVE_PIXELS` を変更して挙動を調整できます。

トラブルシューティング
- HID が動作しない場合は、board core や framework の設定、または USB ポートの状態を確認してください。
- PlatformIO が見つからない場合は、PlatformIO をインストールするか、Arduino IDE でプロジェクトを移植してください。
