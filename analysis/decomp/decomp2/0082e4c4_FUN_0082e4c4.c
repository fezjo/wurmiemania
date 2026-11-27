// 0082e4c4 FUN_0082e4c4 size=947

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0082e4c4(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x82e4d8;
  FUN_0082e2bc(DAT_008c5a40);
  puStack_14 = &LAB_0082e877;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  DAT_008c5a3c = DAT_008c5a3c + 1;
  if (DAT_008c5a38 == (HMODULE)0x0) {
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    DAT_008c5a38 = LoadLibraryA("uxtheme.dll");
    if (DAT_008c5a38 != (HMODULE)0x0) {
      DAT_008c5978 = GetProcAddress(DAT_008c5a38,"OpenThemeData");
      DAT_008c597c = GetProcAddress(DAT_008c5a38,"CloseThemeData");
      _DAT_008c5980 = GetProcAddress(DAT_008c5a38,"DrawThemeBackground");
      _DAT_008c5984 = GetProcAddress(DAT_008c5a38,"DrawThemeText");
      _DAT_008c5988 = GetProcAddress(DAT_008c5a38,"GetThemeBackgroundContentRect");
      _DAT_008c598c = GetProcAddress(DAT_008c5a38,"GetThemeBackgroundContentRect");
      _DAT_008c5990 = GetProcAddress(DAT_008c5a38,"GetThemePartSize");
      _DAT_008c5994 = GetProcAddress(DAT_008c5a38,"GetThemeTextExtent");
      _DAT_008c5998 = GetProcAddress(DAT_008c5a38,"GetThemeTextMetrics");
      _DAT_008c599c = GetProcAddress(DAT_008c5a38,"GetThemeBackgroundRegion");
      _DAT_008c59a0 = GetProcAddress(DAT_008c5a38,"HitTestThemeBackground");
      DAT_008c59a4 = GetProcAddress(DAT_008c5a38,"DrawThemeEdge");
      _DAT_008c59a8 = GetProcAddress(DAT_008c5a38,"DrawThemeIcon");
      _DAT_008c59ac = GetProcAddress(DAT_008c5a38,"IsThemePartDefined");
      DAT_008c59b0 = GetProcAddress(DAT_008c5a38,"IsThemeBackgroundPartiallyTransparent");
      _DAT_008c59b4 = GetProcAddress(DAT_008c5a38,"GetThemeColor");
      _DAT_008c59b8 = GetProcAddress(DAT_008c5a38,"GetThemeMetric");
      _DAT_008c59bc = GetProcAddress(DAT_008c5a38,"GetThemeString");
      _DAT_008c59c0 = GetProcAddress(DAT_008c5a38,"GetThemeBool");
      _DAT_008c59c4 = GetProcAddress(DAT_008c5a38,"GetThemeInt");
      _DAT_008c59c8 = GetProcAddress(DAT_008c5a38,"GetThemeEnumValue");
      _DAT_008c59cc = GetProcAddress(DAT_008c5a38,"GetThemePosition");
      _DAT_008c59d0 = GetProcAddress(DAT_008c5a38,"GetThemeFont");
      _DAT_008c59d4 = GetProcAddress(DAT_008c5a38,"GetThemeRect");
      _DAT_008c59d8 = GetProcAddress(DAT_008c5a38,"GetThemeMargins");
      _DAT_008c59dc = GetProcAddress(DAT_008c5a38,"GetThemeIntList");
      _DAT_008c59e0 = GetProcAddress(DAT_008c5a38,"GetThemePropertyOrigin");
      _DAT_008c59e4 = GetProcAddress(DAT_008c5a38,"SetWindowTheme");
      _DAT_008c59e8 = GetProcAddress(DAT_008c5a38,"GetThemeFilename");
      _DAT_008c59ec = GetProcAddress(DAT_008c5a38,"GetThemeSysColor");
      _DAT_008c59f0 = GetProcAddress(DAT_008c5a38,"GetThemeSysColorBrush");
      _DAT_008c59f4 = GetProcAddress(DAT_008c5a38,"GetThemeSysBool");
      _DAT_008c59f8 = GetProcAddress(DAT_008c5a38,"GetThemeSysSize");
      _DAT_008c59fc = GetProcAddress(DAT_008c5a38,"GetThemeSysFont");
      _DAT_008c5a00 = GetProcAddress(DAT_008c5a38,"GetThemeSysString");
      _DAT_008c5a04 = GetProcAddress(DAT_008c5a38,"GetThemeSysInt");
      DAT_008c5a08 = GetProcAddress(DAT_008c5a38,"IsThemeActive");
      DAT_008c5a0c = GetProcAddress(DAT_008c5a38,"IsAppThemed");
      _DAT_008c5a10 = GetProcAddress(DAT_008c5a38,"GetWindowTheme");
      _DAT_008c5a14 = GetProcAddress(DAT_008c5a38,"EnableThemeDialogTexture");
      _DAT_008c5a18 = GetProcAddress(DAT_008c5a38,"IsThemeDialogTextureEnabled");
      _DAT_008c5a1c = GetProcAddress(DAT_008c5a38,"GetThemeAppProperties");
      _DAT_008c5a20 = GetProcAddress(DAT_008c5a38,"SetThemeAppProperties");
      _DAT_008c5a24 = GetProcAddress(DAT_008c5a38,"GetCurrentThemeName");
      _DAT_008c5a28 = GetProcAddress(DAT_008c5a38,"GetThemeDocumentationProperty");
      DAT_008c5a2c = GetProcAddress(DAT_008c5a38,"DrawThemeParentBackground");
      _DAT_008c5a30 = GetProcAddress(DAT_008c5a38,"EnableTheming");
    }
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0082e87e;
  puStack_14 = (undefined1 *)0x82e876;
  FUN_0082e2c4(DAT_008c5a40);
  return;
}

