// 00873f78 FUN_00873f78 size=149

void FUN_00873f78(uint *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uStack_128;
  undefined1 *puStack_124;
  undefined1 *puStack_120;
  byte local_110 [256];
  uint *local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_120 = local_110 + 0x10c;
  local_10 = (uint *)0x0;
  puStack_124 = &LAB_0087400d;
  uStack_128 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_128;
  local_c = 0;
  local_8 = param_1;
  if ((DAT_008c86fc != (undefined4 *)0x0) && (iVar2 = DAT_008c86fc[2], -1 < iVar2 + -1)) {
    iVar3 = 0;
    uVar4 = true;
    do {
      iVar1 = FUN_00819334(DAT_008c86fc,iVar3);
      FUN_00803ad4(iVar1,local_110);
      FUN_00804b98((int *)&local_10,local_110);
      FUN_00804d40(local_10,local_8);
      if ((bool)uVar4) {
        local_c = iVar1;
        break;
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
      uVar4 = iVar2 == 0;
    } while (!(bool)uVar4);
  }
  *in_FS_OFFSET = uStack_128;
  puStack_120 = &LAB_00874014;
  puStack_124 = (undefined1 *)0x87400c;
  FUN_00804934((int *)&local_10);
  return;
}

