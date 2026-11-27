// 0080b34c FUN_0080b34c size=121

void FUN_0080b34c(int param_1,int *param_2,undefined *param_3)

{
  uint uVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined **ppuVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined *)0x0;
  puStack_20 = &LAB_0080b3c5;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = param_1;
  if (param_3 != (undefined *)0x0) {
    FUN_0080b294(param_1,param_2);
    ppuVar3 = &local_c;
    uVar1 = FUN_00804bf4((int)param_3);
    FUN_00804e54(local_8,*param_2,uVar1,(int *)ppuVar3);
    iVar2 = FUN_00808a98(param_3,local_c);
    if (iVar2 == 0) {
      iVar2 = FUN_00804bf4((int)param_3);
      *param_2 = *param_2 + iVar2;
    }
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0080b3cc;
  puStack_20 = (undefined1 *)0x80b3c4;
  FUN_00804934((int *)&local_c);
  return;
}

