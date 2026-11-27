// 008278ec FUN_008278ec size=126

void FUN_008278ec(undefined4 *param_1,uint *param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_124;
  undefined1 *puStack_120;
  undefined1 *puStack_11c;
  byte local_10c [256];
  uint *local_c;
  undefined4 local_8;
  
  puStack_11c = local_10c + 0x108;
  local_c = (uint *)0x0;
  puStack_120 = &LAB_0082796a;
  uStack_124 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_124;
  iVar2 = param_1[2] + -1;
  uVar3 = iVar2 == 0;
  local_8 = param_2;
  if (-1 < iVar2) {
    do {
      piVar1 = (int *)FUN_00819334(param_1,iVar2);
      FUN_00803ad4(*piVar1,local_10c);
      FUN_00804b98((int *)&local_c,local_10c);
      FUN_00804d40(local_c,local_8);
      if ((bool)uVar3) break;
      iVar2 = iVar2 + -1;
      uVar3 = iVar2 == -1;
    } while (!(bool)uVar3);
  }
  *in_FS_OFFSET = uStack_124;
  puStack_11c = &LAB_00827971;
  puStack_120 = (undefined1 *)0x827969;
  FUN_00804934((int *)&local_c);
  return;
}

