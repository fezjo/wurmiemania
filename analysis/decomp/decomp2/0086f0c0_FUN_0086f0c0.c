// 0086f0c0 FUN_0086f0c0 size=155

void FUN_0086f0c0(uint *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uStack_124;
  undefined1 *puStack_120;
  undefined1 *puStack_11c;
  byte local_10c [256];
  uint *local_c;
  undefined4 local_8;
  
  puStack_11c = local_10c + 0x108;
  local_c = (uint *)0x0;
  puStack_120 = &LAB_0086f15b;
  uStack_124 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_124;
  local_8 = 0;
  if ((DAT_008c86d4 != (undefined4 *)0x0) && (iVar3 = DAT_008c86d4[2], -1 < iVar3 + -1)) {
    iVar2 = 0;
    uVar4 = true;
    do {
      iVar1 = FUN_00819334(DAT_008c86d4,iVar2);
      FUN_00803ad4(iVar1,local_10c);
      FUN_00804b98((int *)&local_c,local_10c);
      FUN_00804d40(local_c,param_1);
      if ((bool)uVar4) {
        local_8 = FUN_00819334(DAT_008c86d4,iVar2);
        break;
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + -1;
      uVar4 = iVar3 == 0;
    } while (!(bool)uVar4);
  }
  *in_FS_OFFSET = uStack_124;
  puStack_11c = &LAB_0086f162;
  puStack_120 = (undefined1 *)0x86f15a;
  FUN_00804934((int *)&local_c);
  return;
}

