![PS4-EDK2 — PlayStation 4 向け UEFI ファームウェアと Windows ドライバ](../banner.png)

[English](../../README.md) · [最新版をダウンロード](https://github.com/NarYuki/PS4-EDK2/releases/latest) · [インストールガイド](windows-install.md) · [ビルド手順（英語）](../build.md)

# PS4-EDK2

PS4-EDK2 は、GoldHEN を導入した PlayStation 4 で Windows 10 / 11 を起動するためのプロジェクトです。
PS4 用アプリ **42EDK II** で内蔵ドライブに仮想ディスクを作成し、UEFI ファームウェアを起動します。
Windows からは、この仮想ディスクが NVMe ドライブとして認識されます。

> [!IMPORTANT]
> issue をいただけることにはとても感謝しています。いただいた内容をもとに、できる限りのことはします。
>
> しかし、私たちが動作を確認できる本体は PS4 Slim（CUH-2100A）だけです。ほかの機種については、issue やログをいただいても、推測で実装することしかできません。
>
> **お使いの本体で本当に動かしたい場合は、リポジトリを clone して[ビルド](../build.md)し、ご自身の PS4 でデバッグしたうえで、その成果を[プルリクエスト](../../CONTRIBUTING.md)で送っていただけると助かります。**

> [!WARNING]
> ドライバは未完成です。セキュリティ上の脆弱性を生んだり、マルウェアに対して無防備になったり、インストールした OS に深刻な損傷を与えたりする可能性があります。
>
> 脱獄とこのプロジェクトの性質上、生じうるいかなる損害、データの消失、セキュリティ上の問題、その他の結果についても、私たちは一切の責任を負いません。すべて自己責任でお使いください。
>
> Windows ドライバは Microsoft の署名を受けていない非公式ドライバです。テスト署名版（**Secure Boot オフ**、テストモード）か、
> CKS 版（**Secure Boot オン**、custom kernel signers。Windows 10 では非公式な方法）のどちらかを使います。
> 動作を確認したのは PS4 Slim（CUH-2100A、システムソフトウェア 12.50）1 台です。

> [!CAUTION]
> **GPU ドライバ：現状ゲーム用途には向きません。** GPU ドライバ（ps4gpu）は、AMD の未公開の開発キット用 GPU マイクロコードで開発・調整しました。
> 配布版のドライバは、ファームウェアが起動のたびにお使いの PS4 のシステムソフトウェアから取り出すマイクロコードで動作し、こちらへの最適化はまだ済んでいません。
> デスクトップ、ブラウザ、動画は動きますが、ゲームは遅い、カクつく、固まることがあります。
> 開発キットのマイクロコードをご自身でお持ちの場合は、それ向けにビルドしたドライバが最も安定し、完成度の高い構成です。私たちのテストでは GTA IV、Muse Dash、Minecraft がすべて問題なく動きました。[開発キットのマイクロコード向けのビルド](ps4gpu.md#開発キットのマイクロコード向けのビルド)をご覧ください。
> このマイクロコードは本プロジェクトでは提供しておらず、再配布も禁止です。

## はじめに

USB キーボードと Windows のインストール用 USB メモリを用意してください。
内蔵ドライブには、仮想ディスク用に 64 GB 以上、PS4 用に別途 10 GiB の空き容量が必要です。

1. [最新リリース](https://github.com/NarYuki/PS4-EDK2/releases/latest)から、**42EDK II** の `.pkg`（ファームウェア同梱）、ドライバパッケージ（`PS4-Windows-Drivers.zip` か `PS4-Windows-Drivers-CKS.zip`）、`42EDK2-Dashboard.exe` をダウンロードします。
2. GoldHEN の **Package Installer** で `.pkg` をインストールし、**BinLoader**（ポート 9090）を有効にします。
3. **42EDK II** を開き、「ディスク」から仮想ディスクを作成します。
4. [Windows インストールガイド](windows-install.md)に沿って USB メモリを準備し、Windows を入れ、ダッシュボードでドライバをセットアップします。

署名方式は、テスト署名版（Secure Boot オフ、手順が簡単）か CKS 版（Secure Boot オン）から選びます。
現状では CKS 版の使用は 99% おすすめできません（テスト段階で、非常に不安定であり、Windows を破壊する可能性があります）。テストモードを拒否するアンチチート付きのゲームを使う場合だけ検討してください。
GPU アクセラレーションはインストール直後は無効です。`ps4gpu\set-stage.cmd 8` で有効にします（再起動 2 回、ガイド参照）。

UEFI の設定画面を開くには、42EDK II で「起動」を選び、ロゴの表示中に **F2**、**Esc**、**↓** のいずれかを押します。

## 機種別の動作状況

v1.0.4 までに届いた報告をもとにしています。報告の多くは v1.0.4 の修正より前の v1.0.3 以前によるものです。

| 機種 | UEFI と設定画面 | Windows | GPU ドライバ（ps4gpu） | 報告 |
| --- | --- | --- | --- | --- |
| PS4 Slim CUH-2xxx | 動作 | 動作 | 動作 | 開発者が確認済み。映像が出ない、仮想ディスクが出ないという報告もあるため、起動ログをお送りください（[#27](https://github.com/NarYuki/PS4-EDK2/issues/27)、[#38](https://github.com/NarYuki/PS4-EDK2/issues/38)） |
| PS4 初期型 CUH-12xx | 動作（HDMI は v1.0.4 から） | 動作：Windows 10 22H2、有線 LAN・Wi-Fi も動作 | 未対応：テスト待ち（[#33](https://github.com/NarYuki/PS4-EDK2/pull/33)） | [#26](https://github.com/NarYuki/PS4-EDK2/issues/26)、[#29](https://github.com/NarYuki/PS4-EDK2/pull/29) |
| PS4 初期型 CUH-10xx/11xx | 動作（HDMI と USB は v1.0.4 から） | CPU が AMD-V なしと報告する機種では不可（CUH-1108 で確認） | 未対応：テスト待ち（[#33](https://github.com/NarYuki/PS4-EDK2/pull/33)） | [#29](https://github.com/NarYuki/PS4-EDK2/pull/29)、[#34](https://github.com/NarYuki/PS4-EDK2/pull/34) |
| PS4 Pro CUH-7xxx | UEFI と Windows セットアップまで到達 | セットアップが止まる、USB が切れる。v1.0.4 で修正済み・未検証 | Pro の GPU 用ドライバなし | [#32](https://github.com/NarYuki/PS4-EDK2/issues/32)、[#35](https://github.com/NarYuki/PS4-EDK2/issues/35) |

動作が異なる場合は、型番（CUH-xxxx）、システムソフトウェアのバージョン、最後に表示された画面、42EDK II 1.04 が書き出す `/data/4edk2/uefi-log.txt` を添えて、[動作報告フォーム](https://github.com/NarYuki/PS4-EDK2/issues/new/choose)からお知らせください。

## 対応機能

| 項目 | 対応内容 |
| --- | --- |
| 通信 | 有線 LAN。Wi-Fi（WPA2・OWE）と Bluetooth のドライバも配布 ZIP にありますが、現状不安定なため非推奨です（有線 LAN を使ってください） |
| グラフィックス | [ps4gpu](ps4gpu.md)（配布 ZIP に同梱）で Direct3D 9/11/12、Vulkan、OpenGL、H.264 デコード。入れない場合はファームウェアのフレームバッファで表示 |
| 周辺機器 | HDMI 映像・音声出力、USB キーボード・マウス・ストレージ |
| ファームウェア | 仮想 NVMe ディスク、ファン制御、fTPM 2.0、Secure Boot |

## アプリとファームウェアの更新

42EDK II は起動時に更新を確認します。個別に承認するとダウンロードが始まります。アプリ本体の更新は GoldHEN でインストールするパッケージとして保存し、ファームウェアの更新はアプリ内で完了します。

- **アプリ本体** — 「設定」→「情報」→「42EDK II」から再確認できます。パッケージは `/data/pkg` に保存されます。アプリを終了し、GoldHEN の **Package Installer** でインストールしてください。1.00〜1.04 からはこの方式へ自動で更新できないため、一度だけ[最新リリース](https://github.com/NarYuki/PS4-EDK2/releases/latest)の `.pkg` を手動でインストールしてください。
- **ベータ版** — 「設定」→「情報」→「ベータ版の更新」をオンにすると、正式リリース前の版も更新の対象になります。
- **ファームウェア** — 「ネットワークから更新」で再確認できます。別途インストールしたファームウェアが同梱版より優先されます。
- **USB** — [ps4-uefi.bin](https://github.com/NarYuki/PS4-EDK2/releases/latest/download/ps4-uefi.bin) を USB メモリの `4edk2/ps4-uefi.bin` に保存し、「USB から更新」を選びます。

## ソースコードとライセンス

[ビルドガイド（英語）](../build.md)にリポジトリの構成と Linux でのビルド手順をまとめています。
各コンポーネントの[ライセンス](../../THIRD-PARTY.md)と[クレジット](../../README.md#credits)もご覧ください。
不具合の報告や変更の提案は[参加方法（英語）](../../CONTRIBUTING.md)を、脆弱性の報告は[非公開の窓口（英語）](../../SECURITY.md)をご利用ください。
