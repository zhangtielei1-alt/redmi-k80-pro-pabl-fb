# Redmi K80 Pro (miro) PABL-FB 适配

面向红米 K80 Pro（`miro` / `24122RKC7C` / `24122RKC7G`）的 [PABL-FB](https://github.com/WASDDestroy/post-abl-fastboot) 设备适配源码与离线引导脚本。

锁定基线：国行 HyperOS 4 `OS4.0.4.0.XOMCNXM`（Android 17，安全补丁 2026-11-01）。

> 当前状态：已完成 EDK2 干净构建和 `verify_rebuilt_images.py` 全量校验（`ALL VERIFICATION CHECKS PASSED.`）。2026-12-30 已有 K80 Pro 测试者反馈：使用成品包刷入成功，PABL-FB 启动、Android 启动及常用功能正常（非作者本人实测，样本有限）。首次使用仍请务必先备份，并先做非破坏性内存引导测试。

## 本仓库包含

- `config/devices/sm8750/xiaomi-miro.json`：K80 Pro 声明式设备档案
- `src_overlay/Platforms/PakalaPkg/Device/xiaomi-miro/`：DXE 清单、APRIORI、PCD、内存映射、配置映射与占位 DTB/DSDT
- `patches/miro-adaptation.patch`：相对上游 `post-abl-fastboot` 的 Git 二进制补丁
- `guide/`：Windows 离线引导脚本（`一键伪回锁.bat` / `一键还原原厂.bat`）与备份脚本
- `tools/pack_trailing.c`：PABL-FB + 原厂 boot 的单文件无损尾随引导打包工具
- `docs/adaptation.md`：适配细节、固件哈希与验证记录

本仓库不含以下二进制文件：原厂 `boot`、原厂 `abl`、原厂 GPT、由原厂文件生成的 GPT4，以及任何闭源厂商固件。请按下方流程自行从官方 OTA/线刷包提取并构建。

## 适配要点

- 机型：Redmi K80 Pro（`miro`），SM8750 / `PakalaPkg`
- 显示：1440×3200 O11U 面板，`PcdPablTopSafeAreaPx = 120`
- 内存布局：复用小米 SM8750 `HWFence Shmem` 隔离布局
- 8 个 Post-ABL DXE 补丁：`ClockDxe`、`SPMIDxe`、`QcomWDogDxe`、`UFSDxe`、`UsbConfigDxe`、`EXFG` 沿用已验证的小米 SM8750 偏移；`PmicDxe`、`QcomChargerDxeLA` 针对 `OS4.0.4.0.XOMCNXM` 重新逆向
- `init_boot` 已核对 `InjectMiProductMountEntries` 与 `0x0004D401` 指令对，现有 `OemPlatformLibXiaomi` 可直接命中
- NO_AVB 使用旧版官方 `OS3.0.5.0.WOMCNXM` 的 `abl`；已有测试者反馈实机可用（非作者复测）

## 构建

在上游 `WASDDestroy/post-abl-fastboot` 仓库中应用本仓库补丁（或把 `config/` 与 `src_overlay/` 覆盖进去）：

```bash
git clone https://github.com/WASDDestroy/post-abl-fastboot.git
cd post-abl-fastboot
git apply /path/to/k80pro-pabl-repo/patches/miro-adaptation.patch

# 官方 OTA：miro-ota_full-OS4.0.4.0.XOMCNXM-user-17.0-b1af61d64f.zip
python3 scripts/extract_dxe.py --device sm8750/xiaomi-miro --firmware /path/to/ota.zip
bash scripts/build.sh --device sm8750/xiaomi-miro --clean
python3 scripts/verify_rebuilt_images.py --device-spec sm8750/xiaomi-miro
```

构建产物：

```text
output/target/product/sm8750/xiaomi-miro/nosb_debug/images/uefi_miro_nosb_v4.img
```

校验脚本应输出：`ALL VERIFICATION CHECKS PASSED.`

## 准备引导包所需文件

`guide/` 下的脚本会检查以下文件，缺失时会拒绝刷入。请由你自行生成/提取：

```text
guide/firmware/uefi_miro_nosb_v4.img                 # 上述构建产物
guide/firmware/K80Pro_PABL-FB_lossless_boot.img      # 本仓库 tools/pack_trailing.c 打包生成
guide/firmware/abl_OS3.0.5.0.WOMCNXM_miro.img        # 官方 OS3.0.5.0 OTA 提取的 abl
guide/firmware/Fastboot_GPT_both4_A.bin              # gpt_tool.py noavb-rename 生成
guide/restore/Fastboot_GPT_both4_stock_A.bin          # 原厂 A 槽 GPT4（回滚用）
guide/restore/boot_OS4.0.4.0.XOMCNXM_stock.img        # 原厂 boot.img
guide/restore/abl_OS4.0.4.0.XOMCNXM_stock.img         # 原厂 abl
```

单文件引导镜像可以由上游仓库的 `android_ota/src/trailing_boot_host.c` 与本仓库 `tools/pack_trailing.c` 生成：

```bash
clang -O2 -I android_ota/src \
  tools/pack_trailing.c android_ota/src/trailing_boot_host.c android_ota/src/crypto_util.c \
  -lz -o pack_trailing
./pack_trailing uefi_miro_nosb_v4.img boot_OS4.0.4.0.XOMCNXM_stock.img K80Pro_PABL-FB_lossless_boot.img
```

## 使用引导脚本

1. Windows 10/11 解压 `guide/`，把 Google `platform-tools` 解压到 `guide/platform-tools\`，或把 `adb`/`fastboot` 加入 PATH。
2. 手机已解锁 Bootloader、已 Root、开启 USB 调试，FinaSU/KernelSU 授予 Shell Root。
3. 双击 `guide/一键伪回锁.bat`：
   - `[2]` 先做 ADB Root 只读备份，确认生成 `backup_miro\boot_a.img` 与 `abl_a.img`
   - `[1]` 做 `fastboot boot` 非破坏性测试
   - `[3]` 输入 `MIRO` 正式写入：旧 ABL → 单文件引导镜像 → NO_AVB GPT4
4. 首次进入 PABL-FB 同意协议后，把 `Primary Boot OS` 设为 `Android (Trailing Boot)`，再启动。
5. 若默认 GREEN 无法解密 `/data`，不要清数据，在 PABL Fastboot 尝试：
   ```text
   fastboot oem noavb-orange 1
   fastboot oem boot-android
   ```
6. 还原原厂：双击 `guide/一键还原原厂.bat`，输入 `RESTORE`。

仅支持 K80 Pro 国行 A 槽。不要执行 `fastboot -w`、清 `userdata`/`metadata`、`fastboot --set-active`，恢复原厂前不要回锁 Bootloader。PABL 阶段电池温度保护不完整，禁止高温/低温/无人值守长时间充电。

## 致谢与许可

- 上游项目：[WASDDestroy/post-abl-fastboot](https://github.com/WASDDestroy/post-abl-fastboot)（原作者 coolapk@WASD_Destroy）
- 自动化脚本思路参考：[xuyi726/pabl-fb-auto-relock](https://github.com/xuyi726/pabl-fb-auto-relock)（coolapk@許憶）
- 本仓库遵循 PABL-FB 非商业个人使用许可协议，完整文本见 `LICENSE` 与 `THIRD_PARTY_NOTICES.md`。`LICENSE-AUTO-RELOCK.txt` 保留自动脚本的特别禁止收费声明与署名。
- 严禁使用本仓库或其衍生脚本给他人收费代刷、倒卖或删除原作者/二改作者署名；仅限个人非商业学习与自用。

本项目不是上游官方发布，问题反馈请在本仓库 Issues 提出；涉及上游固件/工具的问题请同时参考上游仓库。
