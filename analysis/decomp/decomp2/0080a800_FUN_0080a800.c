// 0080a800 FUN_0080a800 size=334

void FUN_0080a800(int param_1,int *param_2,undefined4 param_3,int param_4)

{
  LPCSTR lpFormat;
  LCID Locale;
  uint uVar1;
  undefined4 *in_FS_OFFSET;
  DWORD dwFlags;
  SYSTEMTIME *lpDate;
  CHAR *lpDateStr;
  int iVar2;
  int *piVar3;
  undefined4 uStack_130;
  undefined1 *puStack_12c;
  undefined1 *puStack_128;
  undefined4 local_11c;
  CHAR local_118 [256];
  SYSTEMTIME local_18;
  undefined4 local_8;
  
  puStack_128 = local_118 + 0x114;
  local_11c = (undefined *)0x0;
  local_8 = (undefined *)0x0;
  puStack_12c = &LAB_0080a94e;
  uStack_130 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_130;
  FUN_00804934(param_2);
  local_18.wYear = *(WORD *)(param_4 + -0xe);
  local_18.wMonth = *(WORD *)(param_4 + -0x10);
  local_18.wDay = *(WORD *)(param_4 + -0x12);
  FUN_008049cc(&local_8,0x80a964);
  iVar2 = 0x100;
  lpDateStr = local_118;
  lpFormat = FUN_00804df4(local_8);
  lpDate = &local_18;
  dwFlags = 4;
  Locale = GetThreadLocale();
  iVar2 = GetDateFormatA(Locale,dwFlags,lpDate,lpFormat,lpDateStr,iVar2);
  if (iVar2 != 0) {
    FUN_00804ba4(param_2,local_118,0x100);
    if (param_1 == 1) {
      if (DAT_008c5744 == 4) {
        if (DAT_008c5748 == 1) {
          iVar2 = FUN_00804bf4(*param_2);
          iVar2 = FUN_0080cda4((undefined *)*param_2,iVar2);
          if (iVar2 == 4) {
            iVar2 = FUN_0080ceb4((undefined *)*param_2,3);
            FUN_00804b2c(&local_11c,local_118 + iVar2 + -1);
            uVar1 = FUN_0080cf18(local_11c,2);
            FUN_00804a24(param_2,(undefined4 *)(local_118 + iVar2 + -1),uVar1);
          }
        }
      }
      else if (DAT_008c5744 == 0x11) {
        piVar3 = param_2;
        uVar1 = FUN_0080cf18((undefined *)*param_2,1);
        FUN_00804e54(*param_2,1,uVar1,piVar3);
      }
    }
  }
  *in_FS_OFFSET = uStack_130;
  puStack_128 = &LAB_0080a955;
  puStack_12c = (undefined1 *)0x80a945;
  FUN_00804934(&local_11c);
  puStack_12c = (undefined1 *)0x80a94d;
  FUN_00804934(&local_8);
  return;
}

