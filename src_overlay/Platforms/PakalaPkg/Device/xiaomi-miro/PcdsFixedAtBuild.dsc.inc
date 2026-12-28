[PcdsFixedAtBuild.common]
  gArmTokenSpaceGuid.PcdSystemMemorySize|0x300000000        # 12GB baseline (RamPartitionDxe probes full RAM)

  # Redmi K80 Pro (miro) 1440x3200 CMD-Mode OLED (Panel_O11U_42_02_0a/0b)
  gAndromedaPkgTokenSpaceGuid.PcdMipiFrameBufferWidth|1440
  gAndromedaPkgTokenSpaceGuid.PcdMipiFrameBufferHeight|3200

  # SMBIOS Info (Redmi K80 Pro / miro)
  gAndromedaPkgTokenSpaceGuid.PcdSmbiosSystemBrand|"Xiaomi"
  gAndromedaPkgTokenSpaceGuid.PcdSmbiosSystemRetailSku|"24122RKC7C"
  gAndromedaPkgTokenSpaceGuid.PcdSmbiosSystemRetailModel|"Redmi K80 Pro"
  gAndromedaPkgTokenSpaceGuid.PcdSmbiosSystemModel|"Redmi K80 Pro"
  gAndromedaPkgTokenSpaceGuid.PcdSmbiosBoardModel|"miro"

  gAndromedaPkgTokenSpaceGuid.PcdABLProduct|"miro"
  gAndromedaPkgTokenSpaceGuid.PcdBootHwWdogGuard|TRUE

  # Top safe-area inset for centered punch-hole camera cutout (1440x3200)
  gQcomTokenSpaceGuid.PcdPablTopSafeAreaPx|120

[PcdsDynamicDefault.common]
  gEfiMdeModulePkgTokenSpaceGuid.PcdVideoHorizontalResolution|1440
  gEfiMdeModulePkgTokenSpaceGuid.PcdVideoVerticalResolution|3200
  gEfiMdeModulePkgTokenSpaceGuid.PcdSetupVideoHorizontalResolution|1440
  gEfiMdeModulePkgTokenSpaceGuid.PcdSetupVideoVerticalResolution|3200
  gEfiMdeModulePkgTokenSpaceGuid.PcdSetupConOutColumn|180  # 1440 / 8
  gEfiMdeModulePkgTokenSpaceGuid.PcdSetupConOutRow|168     # 3200 / 19
  gEfiMdeModulePkgTokenSpaceGuid.PcdConOutColumn|180       # 1440 / 8
  gEfiMdeModulePkgTokenSpaceGuid.PcdConOutRow|168          # 3200 / 19
