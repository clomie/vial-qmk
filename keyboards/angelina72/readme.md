# Angelina72

clomie が設計した左右分割の自作キーボード。
Pro Micro (atmega32u4) を左右に 1 枚ずつ搭載し、TRRS ケーブルのソフトシリアル (D2) で通信する。
rev1 と rev2 はキーマトリクスへの配線が異なる。

* Keyboard Maintainer: [clomie](https://github.com/clomie)

## ビルド

```sh
make angelina72/rev1:vial
make angelina72/rev2:vial
```

デフォルトキーマップ (Vial なし) をビルドする場合:

```sh
make angelina72/rev1:default
make angelina72/rev2:default
```

## 書き込み

Pro Micro のブートローダー (caterina) を使う。

```sh
make angelina72/rev1:vial:flash
```

ブートローダーには次のいずれかの方法で入る。

* RST と GND をショートする
* Vial キーマップの Adjust レイヤーにある QK_BOOT を押す
* Esc を押しながら USB を接続する (Bootmagic)
