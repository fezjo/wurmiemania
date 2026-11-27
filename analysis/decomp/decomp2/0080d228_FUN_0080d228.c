// 0080d228 FUN_0080d228 size=100

void FUN_0080d228(LCID param_1)

{
  UINT UVar1;
  int extraout_ECX;
  undefined4 *in_FS_OFFSET;
  byte *pbVar2;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  byte *local_10;
  CHAR local_b [7];
  
  puStack_18 = local_b + 7;
  local_10 = (byte *)0x0;
  puStack_1c = &LAB_0080d28c;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  GetLocaleInfoA(param_1,0x1004,local_b,7);
  FUN_00804ba4((int *)&local_10,local_b,7);
  pbVar2 = local_10;
  UVar1 = GetACP();
  FUN_00808d80(pbVar2,UVar1,extraout_ECX);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0080d293;
  puStack_1c = (undefined1 *)0x80d28b;
  FUN_00804934((int *)&local_10);
  return;
}

