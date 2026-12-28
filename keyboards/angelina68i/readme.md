# Angelina68i

clomie が設計した左右分離一体型の自作キーボード。
1 枚の基板に Pro Micro (atmega32u4) を 1 枚搭載する。
左手と右手のキーは同じ行ピンと列ピンを共有し、ダイオードの向きだけが逆である (Duplex-Matrix)。

* Keyboard Maintainer: [clomie](https://github.com/clomie)
* Hardware Availability: [clomie/angelina68i](https://github.com/clomie/angelina68i)

## ビルド

```sh
make angelina68i:vial
```

デフォルトキーマップ (Vial なし) をビルドする場合:

```sh
make angelina68i:default
```

## 書き込み

Pro Micro のブートローダー (caterina) を使う。

```sh
make angelina68i:vial:flash
```

ブートローダーには次のいずれかの方法で入る。

* 基板のリセットスイッチを押す
* Vial キーマップの Adjust レイヤーにある QK_BOOT を押す
* Esc を押しながら USB を接続する (Bootmagic)
