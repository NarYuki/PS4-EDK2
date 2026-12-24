# 機種別の動作状況

v1.0.6 beta 8 までに届いた報告をもとにしています（2026年12月24日時点）。各行は、その本体で報告された最新の結果です。同じ型番のすべての本体で同じ結果になるとは限りません。開発者の CUH-2100A 以外は、私たち自身では確認できていません。

**型番だけでは結果は決まりません。** 同じ型番でもサウスブリッジが異なることがあります。CUH-2116A、CUH-2216A、CUH-2216B では、Belize と Baikal の両方が報告されています。お使いの本体のサウスブリッジは、PORTING INFO 画面の `sb` の行で確認できます。

✅ Windows が動作 ・ ⚠️ UEFI または Windows セットアップは起動するが問題あり ・ ❌ 映像が正常に出ない、またはロゴで停止 ・ — 記載なし

**既知の問題**

- **Baikal：** Windows セットアップでキーボードとマウスが動きません（[#40](https://github.com/NarYuki/PS4-EDK2/issues/40)、[#65](https://github.com/NarYuki/PS4-EDK2/issues/65)、[#70](https://github.com/NarYuki/PS4-EDK2/issues/70)）。Baikal の本体で Windows が動いたという報告は、まだありません。
- **v1.0.6 ベータの起動が不安定：** 映像が出ない、固まる、電源が落ちるなどで、何度か試す必要のある本体があります（[#62](https://github.com/NarYuki/PS4-EDK2/issues/62)、[#69](https://github.com/NarYuki/PS4-EDK2/issues/69)）。原因はまだ分かっていません。

## PS4 Slim（CUH-2xxx）

GPU ドライバ（ps4gpu）：対応。

| 型番 | サウスブリッジ | システム | PS4-EDK2 | 結果 | 報告 |
| --- | --- | --- | --- | --- | --- |
| CUH-2015A | Belize | 13.02 | v1.0.6b8 | ✅ Windows 10 LTSC 2019 を仮想ディスクにインストール。有線 LAN・Wi-Fi・Bluetooth のドライバが動作。GPU ドライバは LTSC 2019 より新しい Windows 10 が必要 | [#63](https://github.com/NarYuki/PS4-EDK2/issues/63), [#64](https://github.com/NarYuki/PS4-EDK2/issues/64) |
| CUH-2015A | — | 12.52 | v1.0.0 | ✅ USB SSD の Windows To Go がドライバも含めて動作 | [#21](https://github.com/NarYuki/PS4-EDK2/issues/21) |
| CUH-2016A | — | 13.52 | v1.0.1 | ❌ 映像なし。以後の再テストなし | [#15](https://github.com/NarYuki/PS4-EDK2/issues/15) |
| CUH-2016B | Baikal | 13.52 | v1.0.4, v1.0.6b6 | ⚠️ v1.0.4：Windows セットアップは起動するが、キーボードとマウスが動かない。v1.0.6b6：映像なし | [#40](https://github.com/NarYuki/PS4-EDK2/issues/40), [#60](https://github.com/NarYuki/PS4-EDK2/issues/60) |
| **CUH-2100A** | Belize | 12.50 | v1.0.6b3 | ✅ **開発者の実機。** Windows 10 LTSC 2021 と GPU ドライバが動作。v1.0.6b8 は未確認 | — |
| CUH-2115B | Belize | 12.52 | — | ❌ ロゴで停止、キーボード不可。以後の再テストなし | [#20](https://github.com/NarYuki/PS4-EDK2/issues/20) |
| CUH-2116A | Baikal | 12.52 | v1.0.6b8 | ⚠️ Windows セットアップは起動するが、キーボードとマウスが動かない | [#70](https://github.com/NarYuki/PS4-EDK2/issues/70) |
| CUH-2116A | Belize | 14.00 | v1.0.4 | ⚠️ UEFI は動作。USB から Windows を起動するとロゴで停止 | [#41](https://github.com/NarYuki/PS4-EDK2/issues/41) |
| CUH-2116A | — | 13.52 | v1.0.6b6 | ⚠️ Windows セットアップは起動するが、仮想ディスクが出ない | [#53](https://github.com/NarYuki/PS4-EDK2/issues/53) |
| CUH-2215B | — | 14.04 | v1.0.6b8 | ✅ 動作したとの報告。詳細なし | [#68](https://github.com/NarYuki/PS4-EDK2/issues/68) |
| CUH-2216A | Belize | 11.00 | v1.0.4 | ✅ Windows 11 を仮想ディスクにインストール | [#44](https://github.com/NarYuki/PS4-EDK2/issues/44) |
| CUH-2216A | Belize | 14.04 | v1.0.6b8 | ✅ Windows 10 Pro が動作。v1.0.4 では Windows 11 のセットアップが再起動後に最初へ戻った | [#42](https://github.com/NarYuki/PS4-EDK2/issues/42), [#66](https://github.com/NarYuki/PS4-EDK2/issues/66) |
| CUH-2216A | Baikal | 13.52 | v1.0.4, v1.0.6 beta | ⚠️ Windows セットアップは起動するが、キーボードとマウスが動かない。ベータでは DRIVER_PNP_WATCHDOG で停止 | [#54](https://github.com/NarYuki/PS4-EDK2/issues/54), [#55](https://github.com/NarYuki/PS4-EDK2/issues/55) |
| CUH-2216B | Belize | 13.02 | v1.0.6b8 | ✅ Windows をインストールし、すべて動作。ただし起動に成功するのは3回に1回ほど | [#69](https://github.com/NarYuki/PS4-EDK2/issues/69) |
| CUH-2216B | Belize | 13.52 | v1.0.6b6 | ⚠️ 仮想ディスクが出なかった。報告者が自作ビルドで解決し、v1.0.6b8 に同等の修正あり | [#48](https://github.com/NarYuki/PS4-EDK2/issues/48), [#57](https://github.com/NarYuki/PS4-EDK2/issues/57) |
| CUH-2216B | Belize | 9.00 | v1.0.6b8 | ⚠️ Windows 11 のセットアップは起動するが、ドライバを要求される | [#67](https://github.com/NarYuki/PS4-EDK2/issues/67) |
| CUH-2216B | Baikal | 13.52 | v1.0.6b8 | ❌ 映像なし。ログでは UEFI は動いている | [#6](https://github.com/NarYuki/PS4-EDK2/issues/6) |

## PS4 初期型（CUH-10xx、11xx、12xx）

GPU ドライバ（ps4gpu）：未対応、テスト待ち（[#33](https://github.com/NarYuki/PS4-EDK2/pull/33)）。Windows には AMD-V が必要ですが、CUH-11xx では使えないと報告されています。CUH-12xx では使えます。

| 型番 | サウスブリッジ | システム | PS4-EDK2 | 結果 | 報告 |
| --- | --- | --- | --- | --- | --- |
| CUH-1000A | Aeolia | 13.50 | v1.0.0 | ❌ 映像なし。HDMI 対応は v1.0.4 から。以後の再テストなし | [#3](https://github.com/NarYuki/PS4-EDK2/issues/3) |
| CUH-1108 | Aeolia | — | v1.0.3 + #29 | ⚠️ UEFI で映像と USB キーボードが動作。AMD-V がないため Windows は不可 | [#29](https://github.com/NarYuki/PS4-EDK2/pull/29) |
| CUH-1115A | Aeolia | 13.52 | v1.0.4 | ❌ 映像なし（1440×900 のモニター） | [#52](https://github.com/NarYuki/PS4-EDK2/issues/52) |
| CUH-1116A | Aeolia | 13.52 | v1.0.1 | ❌ 映像なし。HDMI 対応は v1.0.4 から。以後の再テストなし | [#10](https://github.com/NarYuki/PS4-EDK2/issues/10) |
| CUH-1116B | Aeolia | 13.52 | v1.0.4 | ⚠️ UEFI は動作。AMD-V がないため Windows は不可 | [#39](https://github.com/NarYuki/PS4-EDK2/issues/39) |
| CUH-12xx | Belize | 9.00 | v1.0.4 | ✅ USB ドライブの Windows 10 22H2 が動作。有線 LAN・Wi-Fi・Bluetooth のドライバが動作。GPU ドライバは未対応 | [#26](https://github.com/NarYuki/PS4-EDK2/issues/26), [#33](https://github.com/NarYuki/PS4-EDK2/pull/33) |
| CUH-12xxA | Belize | 13.50 | v1.0.6b2 | ⚠️ UEFI は動作するが、シャットダウンできない | [#59](https://github.com/NarYuki/PS4-EDK2/issues/59) |
| CUH-1209A | Belize | 14.04 | — | ❌ 映像なし。HDMI 対応の v1.0.4 での再テストなし | [#36](https://github.com/NarYuki/PS4-EDK2/issues/36) |

## PS4 Pro（CUH-7xxx）

GPU ドライバ（ps4gpu）：Pro の GPU 用ドライバはありません。

| 型番 | サウスブリッジ | システム | PS4-EDK2 | 結果 | 報告 |
| --- | --- | --- | --- | --- | --- |
| CUH-7208B | — | 14.00 | v1.0.4 | ❌ 画面に縞模様が出る | [#25](https://github.com/NarYuki/PS4-EDK2/issues/25) |
| CUH-7209B | Baikal | 11.00 | v1.0.6b8 | ⚠️ Windows セットアップは起動するが、キーボードとマウスが動かない。v1.0.6b4 まではロゴで停止 | [#65](https://github.com/NarYuki/PS4-EDK2/issues/65), [#32](https://github.com/NarYuki/PS4-EDK2/issues/32) |
| CUH-7216B | Belize | 11.00 | — | ⚠️ Windows セットアップは起動するが、1～2% で USB ドライブが切れて失敗 | [#35](https://github.com/NarYuki/PS4-EDK2/issues/35) |
| CUH-7xxx | Belize | 14.02 | v1.0.4 | ⚠️ Windows セットアップは起動するが、仮想ディスクが出ない | [#49](https://github.com/NarYuki/PS4-EDK2/issues/49) |

動作が異なる場合は、型番（CUH-xxxx）、システムソフトウェアのバージョン、最後に表示された画面、42EDK II 1.04 が書き出す `/data/4edk2/uefi-log.txt` を添えて、[動作報告フォーム](https://github.com/NarYuki/PS4-EDK2/issues/new/choose)からお知らせください。
