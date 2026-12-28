# CometKernel V1.3 for UranusOS (Galaxy S6 / S6 edge)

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

The script picks the configuration and the name by model. / 腳本依機型自動選擇設定和名稱。

- For Qualcomm models the script builds only the kernel `Image`, for Shannon also `G92X_universal.dtb`. The boot image of SM-G9250 is put together with `tools/make_boot.py` of the source package; that tool is not for other models.
  高通版只產生核心 `Image`，三星版另外產生 `G92X_universal.dtb`；G9250 的開機映像用原始碼包的 `tools/make_boot.py` 組合，這個工具不能用在其他機型。
- KernelSU is part of the source but switched off in both configurations; the script stops if it is on. / KernelSU 在原始碼裡，但兩種設定都已關閉，開著的話腳本會停止。
- The folder `Comet/` (packing tools and old images) is not included, so the packing step of the original `comet.sh` does not work here.
  沒有附 `Comet/`（打包工具和舊映像），所以原本 `comet.sh` 的打包步驟不能用。
- Qualcomm: the Galaxy S6 / S6 edge models with this modem use the same code; only the model in the kernel name differs. Every model still needs its own device tree.
  Only SM-G9250 has been tested with the modem. Note 5 and S6 edge+ need their own build; models with the Samsung modem need the Shannon build.
  高通版：有這顆數據機的 S6／S6 edge 使用相同的程式碼，只有核心名稱裡的型號不同；每個機型仍然要用自己的裝置樹。
  數據機目前只在 SM-G9250 實測過。Note 5 和 S6 edge+ 要另外編譯，三星數據機機型要用三星版。
- `panels_shannon/` is the V1.3 display driver used by the Shannon build. / `panels_shannon/` 是三星版用的 V1.3 螢幕驅動。

License: GPL-2.0, see `COPYING`.
