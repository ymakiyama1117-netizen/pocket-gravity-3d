# Pocket Gravity

[ブラウザで遊ぶ](https://ymakiyama1117-netizen.github.io/pocket-gravity-3d/)

直径1 cmのブラックホールを動かし、最後に土星をまるごと吸い込む短い3Dゲームです。スマホの縦画面、横画面、PCで遊べます。インストールやログインは不要です。

## 遊び方

1. 手近な星やりんごに近づきます。画面左下は真上から見たレーダーです。金色の点は今吸えるもの、水色の輪はおすすめの目標です。
2. 目標に付く ↑ と ↓ は今の高さからの差です。上昇と下降で高さを合わせながら近づいてください。真上や真下からも吸えます。
3. 壊れたブロックが渦を巻いて黒い中心に入ると、1粒ずつ直径が増えます。移動を続けても破片は追ってきます。
4. 直径1.6 cmであひるとエイリアン、2.8 cmでロケット、4.2 cmで土星が吸えます。最後の破片まで吸うとクリア。タイムと吸収数が表示されます。

| 操作 | スマホ | PC |
| --- | --- | --- |
| 前後左右 | 画面をドラッグ | WASD、矢印キー、ドラッグ |
| 上昇・下降 | 右下のボタンを長押し。移動と同時に押せます | E・Q または Space・Shift |
| 音の切り替え | 右上のスピーカー | M |
| 一時停止・再開 | 右上の一時停止ボタン | Esc または P |
| 最初から | 一時停止後に「はじめから」 | R |
| クリア後 | 「もう一度あそぶ」 | Enter |

音は最初のタップまたはキー入力から鳴ります。WebGL と WebAssembly が有効なブラウザを使ってください。

## ソースとビルド

- `game.c` に移動、3次元の距離判定、粉砕、公転、吸収と成長、追従カメラを実装しています。ゲーム上の成長規則として、各物体の加算量を破片に等分し、吸収時に直径の二乗へ加算します。
- `models.h` は6種類のボクセルの座標と色です。粉砕時に1ブロックを2×2×2に割ります。星は640粒、りんごは648粒、エイリアンは1,344粒、あひるは1,200粒、ロケットは2,592粒、土星は3,984粒です。
- `render.h` と `space.h` に頂点生成、投影、陰影とGPU用のGLSLシェーダー、`ui.h` に入力の解釈とUI、`audio.h` に効果音のPCM合成処理があります。
- `index.html` のJavaScriptがブラウザ起動、イベント、WebGL、Canvas 2D、Web AudioとCを接続します。実行時に必要なファイルはこのHTMLと `game.wasm` の2つです。ゲームエンジンや外部の画像・音源は使いません。

配布用の `game.wasm` はビルド済みです。作り直す場合は Zig 0.13.0 の `zig` をPATHに入れ、Windowsのコマンドプロンプトで `build.cmd` を実行してください。Zig同梱のClangでCをコンパイルします。

他の環境でも同じディレクトリで次の2行を実行できます。

```sh
zig cc -target wasm32-freestanding -Oz -g0 -fno-builtin -ffreestanding -nostdlib -Wall -Wextra -c game.c -o game.o
zig wasm-ld --no-entry --allow-undefined --export=init --export=resize --export=frame --export=key --export=pointer --export=cancel --export=audio --strip-all game.o -o game.wasm
```

ローカルではゲームのディレクトリで `python -m http.server 8000 --bind 127.0.0.1` を実行し、[ローカル版](http://127.0.0.1:8000/)を開きます。HTMLの直接ダブルクリックではブラウザがWasmの読み込みを制限する場合があります。
