[English](../../windows/ps4gpu/README.md) · [README に戻る](README.md)

# PS4 GPU ドライバ（ps4gpu）

この文書は [windows/ps4gpu/README.md](../../windows/ps4gpu/README.md) の日本語版です。内容が食い違う場合は英語版が優先されます。

## ビルド

必要なもの：clang-cl / lld-link（LLVM）、python3、`~/dev/wdk` に展開した WDK と SDK の NuGet パッケージ 10.0.26100.0（`windows/README.md` を参照）、上流のチェックアウト。

```sh
git clone https://github.com/D-Ogi/amdgpu-wddm ~/dev/ref/amdgpu-wddm
./build.sh --apply      # 初回のみ：d58af2be + patches/ps4-liverpool.patch でブランチ ps4 を作成
./build.sh              # out/ps4gpu.sys、out/package/
```

`build.sh` は、チェックアウトがブランチ `ps4` 上にあり、`d58af2be` を基にしていて、未コミットの変更がなく、このディレクトリのパッチと一致している場合にのみビルドします。上流のチェックアウトで移植部分を変更したら（そこでコミットし、プッシュはしない）、`./build.sh --patch` でパッチを作り直してください。`AMDGPU_WDDM` と `WDK` で 2 つの場所を変更できます。

リリースビルド（署名済みパッケージ）には、デバッグ用・テスト用の経路は一切含まれません。`PS4GPU_DEBUG_ESCAPES` を定義すると（`build.sh` のカーネル用フラグに `-DPS4GPU_DEBUG_ESCAPES` を追加）、次のものが戻ります。

- UVD ジョブを直接送るエスケープ
- レジストリのスイッチ `Ps4GpuInjectGfxHang`、`Ps4GpuInjectPagingHang`、`Ps4GpuVramLimitMB`、`Ps4GpuPerfLog`、`Ps4GpuPictureDump`、`Ps4GpuPictureNow`
- UVD リングのテストと `Ps4GpuUvd` の診断用ビット（リリースビルドが受け付けるのは 0 と 1 だけ）
- `GuardLog`（カーネルログとコンソールの UART）

このようなビルドには絶対に署名せず、配布もしないでください。ルーターはルートのログを書きません。INF は `RouteLogDirectory` を設定せず、`install.ps1` は以前のパッケージが残したものを削除します。

ドライバは、ファームウェアが起動時に用意する PS4F ACPI テーブルから GPU のマイクロコードを読み込みます。ビルドにマイクロコードのファイルは不要です。テーブルが使えない場合、ドライバはインストール先のディレクトリにある `liverpool_*.bin` を探します。`FW` で渡したファイルは、ローカルで使うためにビルドが `out/package/` にコピーします。

## 開発キットのマイクロコード向けのビルド

ps4gpu は AMD の開発キット用 CP マイクロコード（PFP 229、ME 187、CE 122、MEC 421、SDMA 76）の上で開発しました。これを使うとドライバは本来の性能を発揮します。最も安定し、完成度が高く、ゲームが最もよく動く構成です。この方法でビルドしたドライバでは、私たちのテスト（PS4 Slim CUH-2100A）で GTA IV、Muse Dash、Minecraft がすべて問題なく動きました。リリースビルドはその代わりに、ファームウェアが起動時に Orbis から取り出すマイクロコード（前述の PS4F テーブル）を使います。こちらは一部のパケットの扱いが異なります（`umd/retail/README.md`）。

開発キットのマイクロコードは本プロジェクトに含まれておらず、配布もしていません。ご自身で入手したものだけを使い、それ自体も、それを含むパッケージも共有しないでください。

1. `PS4GPU_KIT_UCODE=1` を付けてドライバをビルドします。ドライバは PS4F テーブルを使わず、自身のディレクトリから 8 つのイメージを読み込むようになります。

   ```sh
   PS4GPU_KIT_UCODE=1 bash ci-build.sh        # パッケージ全体（Linux）
   PS4GPU_KIT_UCODE=1 ./build.sh               # または：カーネルドライバとパッケージ（ユーザーモードの DLL はビルド済みの場合）
   ```

   ユーザーモードのドライバは変更不要です。`umd/` にある配布版向けの修正は、開発キットのマイクロコードでもそのまま動きます。
2. 8 つのファイルを `out/package/` の `install.cmd` と同じ場所に置きます。ファイル名は正確に `liverpool_pfp.bin`、`liverpool_me.bin`、`liverpool_ce.bin`、`liverpool_mec.bin`、`liverpool_mec2.bin`、`liverpool_rlc.bin`、`liverpool_sdma.bin`、`liverpool_sdma1.bin` にしてください（amdgpu のファイル形式で、元のヘッダー付き）。`install.ps1` がドライバにコピーします。
3. 下の手順でインストールします。読み込む前にすべてのイメージを検証し、欠けているか不正なものが 1 つでもあれば GPU は無効のまま（表示のみ）になり、理由はカーネルログ（`liverpool: ucode: FAIL ...`）に残ります。開発キット向けビルドは起動時に `liverpool: ucode: kit build, reading the driver directory` と記録します。

このパッケージは自分だけで使ってください。公開せず、リリース用の証明書で署名することも絶対にしないでください。

## インストール

1. 初回のみテスト署名を有効にします：`bcdedit /set testsigning on` を実行して再起動。
2. `out/package/` を PS4 にコピーし、`install.cmd` をダブルクリックします。`ps4gbe` と同じ自作のテスト証明書でドライバに署名し、パッケージを追加して GPU に強制的に割り当てます（テスト署名のパッケージは、標準の「Microsoft Basic Display」ドライバより優先度が低いため）。行った処理はすべて同じ場所の `install.log` に記録されます。

ドライバはハイパーバイザー経由（`VMMCALL 'PS4L'`）でコンソールの UART にログを出し、各行の先頭に `ps4gpu: ` が付きます。正常に起動すると `ps4gpu: liverpool: started, display-only, no register written` で終わり、デスクトップが出て 1 分ほどすると `ps4gpu: liverpool: presents for 60 s, confirming this start` と記録されます。

`uninstall.cmd` はパッケージとサービスを削除し、GPU は Basic Display に戻ります。その後に再起動し、もう一度インストールするのは必ずその再起動の後にしてください。

## 画面が黒いままの場合

このイメージでは、上流の起動ループ防止機能が厳格な形で有効になっています。

- デバイスの起動のたびに、他の処理より**先に**回数をレジストリに記録してディスクに書き込みます。回数を記録できない起動は拒否されます。
- 描画が 60 秒続くと、ドライバ自身がその起動を成功と確定し、回数をリセットします。
- 確定していない起動が 2 回記録されると、ドライバは起動を拒否し（`ps4gpu: guard: 2 starts nobody confirmed, refusing to start`）、Windows は Basic Display に戻ります。つまり、起動してマシンが落ちたり固まったりしても、失うのは最大 2 回の起動だけです。
- 逆に言うと、60 秒たつ前に終わるセッションが 2 回続いた場合（デスクトップが出てすぐシャットダウンした場合など）も、未確定の起動が 2 回残ります。`install.cmd` を再実行すると回数がリセットされます。

この防止機能では、ドライバは正常に動いているのに映像だけが出ない、という状態は検知できません。その場合やその他の場合は、次の手順で戻せます。

1. Windows をセーフモードで起動します（起動に 2 回失敗すると Windows が自動修復を表示します：「詳細オプション」→「スタートアップ設定」→「セーフモード」）。Basic Display でデスクトップが表示されます。
2. `uninstall.cmd` を実行して再起動します。

`install.cmd` を再実行すると、防止機能の回数はリセットされます（インストールは意図した新しい試行とみなします）。ドライバのバージョン文字列か上流のベースが変わった後にドライバが読み込みを拒否する場合（`ps4gpu: state: initialization failed 0xC0000059`）は、`uninstall.cmd` を実行して再起動し、もう一度インストールしてください。ドライバはサービスキーの下に、その両方に結び付いた永続的な状態を保存しています。

1 つだけ、こちらが意図して拒否するケースがあります。Windows がメッセージ割り込みではなくライン割り込みを割り当て、かつ前の所有者が GPU の割り込みコントローラーを有効のまま残していた場合、起動は `the GPU interrupt controller is enabled on a line interrupt nobody acknowledges` で失敗します。割り込みの確認応答にはレジスタへの書き込みが必要で、応答されないレベル割り込みは割り込みの嵐になるためです。この場合は Basic Display のままになります。直前のログ行にレジスタの値が出ます。`build.sh` の `FLAGS` に `-DLIVERPOOL_ALLOW_LINE_IH=1` を加えると、この拒否を無効にできます。

### ステージ 1 の元にしたもののライセンス

参照した Linux のファイル（`gmc_v7_0.c`、`cik_ih.c`、`gfx_v7_0.c`、`cik_sdma.c`、`cik.c`、`amdgpu_ucode.h`、`cikd.h`、`asic_reg` のヘッダー、`clearstate_ci.h`）は MIT ライセンスの AMD のコードです。パッチ内の `liverpool_clearstate.h` は、`clearstate_defs.h` と `clearstate_ci.h` をその告知ごとそのまま複製したものです。それ以外は、これらのファイルの手順とレジスタ値をもとにこのドライバのために書いたもので、各手順に元の関数名を記しています。GPL のみの PS4 用ファイル（`liverpool_smu.c`、`ps4_samu_vm.c`）からは何も取り入れていません。それらが設定する SAMU のアドレス空間は、ステージ 1 には含まれません。AMD の GPU マイクロコードはこのリポジトリに含まれていません。

## ライセンス

`crt.c`、`prefix.h`、`checkpe.py`、`build.sh` とこのディレクトリのスクリプトは私たちが書いたものです（`windows/` の他の部分と同じく GPL-2.0）。

パッチと、それからビルドしたすべての `ps4gpu.sys` は amdgpu-wddm を改変したものであり、上流のライセンスである **PolyForm Noncommercial License 1.0.0**（<https://polyformproject.org/licenses/noncommercial/1.0.0>）に従います。非商用での利用に限られます。上流が求める以下の告知は、改変の有無にかかわらず、そのソフトウェアのどの部分の複製にも必ず添えてください（`build.sh` は `out/package/NOTICE.txt` にも書き出します）。告知は原文のまま記載します。

> Required Notice: Copyright (c) 2026 D-Ogi. Licensed under the PolyForm Noncommercial License 1.0.0 (https://polyformproject.org/licenses/noncommercial/1.0.0).

> Required Notice: Unofficial community project, not affiliated with or endorsed by AMD, ASRock or Microsoft. Genuine releases are published only by D-Ogi, as source code with signed checksums (see SECURITY.md). Tester pre-releases are binary zips published by D-Ogi on the GitHub releases page of D-Ogi/amdgpu-wddm, with their SHA256 in the release notes and in manifest.json. A binary obtained anywhere else does not come from this project.

`ps4gpu.sys` は上記プロジェクトのリリースでは**なく**、D-Ogi が配布したものでもありません。amdgpu-wddm に含まれる第三者のコード（AMD の MIT ライセンスのソースとテーブル。同プロジェクトの `THIRD-PARTY.md` を参照）は、それぞれのライセンスに従います。
