# CometKernel V1.3 for UranusOS (Galaxy S6 / S6 edge / S6 edge+ / Note 5)

**CometKernel V1.3** by **garrett20090** + Qualcomm modem support added by **BanLeng**.
Linux 3.10.108, Exynos 7420. Published with permission of garrett20090.
Earlier public version (V1.2): https://github.com/garrett20090/Cometkernel-7420

使用 **garrett20090** 的 **CometKernel V1.3** 核心＋**BanLeng** 新增高通數據機支援的版本。
Linux 3.10.108、Exynos 7420，經 garrett20090 同意發佈。

This is the complete source of the kernel in `OneUI9.0_Mdm9635M_Patch.zip`. All UranusOS changes are already applied; the changes for the
Qualcomm modem are also in `kernel/uranus_mdm9635m.patch` of the source package.
這是刷機包 `OneUI9.0_Mdm9635M_Patch.zip` 裡核心的完整原始碼，UranusOS 的修改已經套用。

Build / 編譯 (clang 12, aarch64-linux-gnu- binutils, bc, flex, bison):

| Command / 指令 | Modem / 數據機 | Kernel name / 核心名稱 | Tested / 實測 |
|---|---|---|---|
| `./build_uranus.sh SM-G9250 4` | Qualcomm MDM9635M | `3.10.108-CometKernel-V1.3-G9250-9x35` | SM-G9250 |
| `./build_uranus.sh SM-G920F 4` | Samsung Shannon | `3.10.108-CometKernel-V1.3-G920F-SS333` | not yet / 還沒 |
| `./build_uranus.sh SM-G928F 4` | Samsung Shannon (S6 edge+) | `3.10.108-CometKernel-V1.3-G928F-SS333` | not yet / 還沒 |
| `./build_uranus.sh SM-N920C 4` | Samsung Shannon (Note 5) | `3.10.108-CometKernel-V1.3-N920C-SS333` | not yet / 還沒 |

The script picks the configuration and the name by model. / 腳本依機型自動選擇設定和名稱。

- For Qualcomm models the script builds only the kernel `Image`, for Shannon also the device tree (`G92X_universal.dtb`, `exynos7420-zenlte_uni_open_09.dtb` or `exynos7420-noblelte_uni_open_09.dtb`). The boot image of SM-G9250 is put together with `tools/make_boot.py` of the source package; that tool is not for other models.
  高通版只產生核心 `Image`，三星版另外產生裝置樹；G9250 的開機映像用原始碼包的 `tools/make_boot.py` 組合，這個工具不能用在其他機型。
- KernelSU is part of the source but switched off by the build script in every configuration; the script stops if it is on. / KernelSU 在原始碼裡，編譯腳本在每種設定都會關閉它，開著的話腳本會停止。
- The folder `Comet/` (packing tools and old images) is not included, so the packing step of the original `comet.sh` does not work here.
  沒有附 `Comet/`（打包工具和舊映像），所以原本 `comet.sh` 的打包步驟不能用。
- Qualcomm: the Galaxy S6 / S6 edge models with this modem use the same code; only the model in the kernel name differs. Every model still needs its own device tree.
  Only SM-G9250 has been tested with the modem. Models with the Samsung modem need the Shannon build. Qualcomm Note 5 / S6 edge+ models are not supported by the script.
  高通版：有這顆數據機的 S6／S6 edge 使用相同的程式碼，只有核心名稱裡的型號不同；每個機型仍然要用自己的裝置樹。
  數據機目前只在 SM-G9250 實測過。三星數據機機型要用三星版；高通的 Note 5 和 S6 edge+ 腳本還不支援。
- `panels_shannon/` is the V1.3 display driver used by the Shannon build. / `panels_shannon/` 是三星版用的 V1.3 螢幕驅動。

License: GPL-2.0, see `COPYING`.
