# Redmi K80 Pro (miro) 适配记录

## 固件基线

- 版本：`OS4.0.4.0.XOMCNXM`（Android 17，安全补丁 2026-11-01）
- 构建指纹：`Redmi/miro/miro:17/CP2A.260605.016/17OS4.0.261118.213134498.QCPECN.S:user/release-keys`
- 官方 OTA：`miro-ota_full-OS4.0.4.0.XOMCNXM-user-17.0-b1af61d64f.zip`

## 锁定哈希

| 文件 | SHA-256 |
| --- | --- |
| `uefi.img`（OTA 原始分区） | `4fe50ec9510e090e29503a92840444b64bf60982dda4dad5566feddaeb898cb7` |
| `uefi.elf`（去尾零，配置锁定值） | `87097ee49ecd84e76bb3c66e5f96f61d3c984f35d5b93a6eba1afeaf651e1ad6` |
| `vendor_boot.img` | `bc82f315c52744aa38c3a06297c1e57dc06145cbdd0832662921863e256d0cff` |
| Android DTB（首个 Sun Alt. Thermal Profile v2 SoC） | `fc5da52a409e1f387d9832b86650b591c617b072227f130ad94c25493fb29fcb` |
| `boot.img` | `b877d20550781b704e91ed24f27d4cfd8eea796c3890558f2d71dbb4f86bb268` |
| `init_boot.img` | `310a37f8c3417fae40585a1e0d9f86c2db3936083509870f3bda75ddbe54b438` |
| `dtbo.img` | `fea5a950c748c7fefff717fed997bfd61ebbe8a1745d9d7aa984ce5aa9c7103d` |
| `abl.img`（OS4.0.4.0 原厂） | `73fedbbe7b78fe3997a052ec8dde5fff0811302d1596d414430606bb6b987458` |
| `abl.img`（OS3.0.5.0 旧版） | `b7faa6690ff7aa91ba6571dd7dbaac05ec3ecb9af2de2c1fc70b5a5249891ecf` |

## 适配细节

- 显示：1440×3200，`Panel_O11U_42_02_0a_dsc_cmd.xml` / `Panel_O11U_42_02_0b_dsc_cmd.xml`，180×168 控制台，顶部安全区 120px
- SMBIOS：`Xiaomi` / `Redmi K80 Pro` / `miro`
- 内存映射：`DXE Heap = 0xBD930000 / 0x174D0000`，`HWFence Shmem = 0xD4E00000 / 0x00300000`，`Kernel Log = 0xF3000000 / 0x00200000`，`UEFI FD = 0xFF300000 / 0x00400000`
- 配置映射：`DloadCookieAddr = 0x01FD9000`，`DRAM_CLK_PERIOD_ADDR = 0x240BA050`，`SharedIMEMBaseAddr = 0x14680000`，`UsbFnIoRevNum = 0x00010001`

### DXE 补丁

- `ClockDxe @0x040E4 -> 13000014`
- `SPMIDxe @0x0157C / 0x02DC0 -> 00008052c0035fd6`
- `QcomWDogDxe @0x02450 -> 00008052c0035fd6`
- `UFSDxe @0x0AFA8 / 0x12050 / 0x1BCCC`
- `UsbConfigDxe @0x03FE4 / 0x04BF8`
- `EXFG @0x01828 -> 0b000014`
- `PmicDxe @0x15DB8 / 0x1F9B8 -> ret`，`@0x17370` 176 字节 EXFG 只读取压跳板
- `QcomChargerDxeLA @0xDDF8 / 0xDE00 -> mov x0,xzr / mov w2,#25`

### 验证记录

- `extract_dxe.py`：66 个原厂 DXE，8 个补丁，88 个 RawFiles，DTB 校验通过
- `verify_rebuilt_images.py --device-spec sm8750/xiaomi-miro`：`ALL VERIFICATION CHECKS PASSED.`
- 单文件尾随引导镜像：字节级逆向还原校验通过，原厂 boot SHA-256 一致
- 社区真机反馈（2026-12-30）：测试者反馈在 Redmi K80 Pro / `OS4.0.4.0.XOMCNXM` 上使用成品包刷入成功，PABL-FB 启动、Android 启动及常用功能正常。该反馈非作者本人复测，样本数量有限；OTA 迁移等长周期场景仍需更多验证。
