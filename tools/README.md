# pack_trailing

将 PABL-FB 前段镜像与原厂 `boot.img` 打包为单文件无损尾随引导镜像。

需在上游 `post-abl-fastboot` 仓库根目录下编译，以便包含 `android_ota/src/common.h` 及 `trailing_boot_host.c`：

```bash
clang -O2 -I android_ota/src \
  /path/to/tools/pack_trailing.c \
  android_ota/src/trailing_boot_host.c \
  android_ota/src/crypto_util.c -lz -o pack_trailing
./pack_trailing uefi_miro_nosb_v4.img boot_OS4.0.4.0.XOMCNXM_stock.img K80Pro_PABL-FB_lossless_boot.img
```

输出文件大小为原厂 boot 分区大小，打包后会做逆向重建校验，确保原厂 boot 可逐字节还原。
