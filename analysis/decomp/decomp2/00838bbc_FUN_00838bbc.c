// 00838bbc FUN_00838bbc size=159

void FUN_00838bbc(int *param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  if (param_1[0x16] == 0) {
    puStack_10 = (undefined1 *)0x838bd5;
    FUN_00825d64();
  }
  else {
    if (param_1[0x17] == 0) {
      puStack_10 = (undefined1 *)0x838bed;
      piVar1 = (int *)FUN_00819724(DAT_008c5b8c);
      puStack_14 = &LAB_00838c41;
      uStack_18 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_18;
      puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
      if (3 < piVar1[2]) {
        puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00838a28();
      }
      iVar2 = (**(code **)(*(int *)param_1[0x16] + 0x48))((int *)param_1[0x16],param_1 + 0x18);
      param_1[0x17] = iVar2;
      FUN_00819188(piVar1,(int)param_1);
      *in_FS_OFFSET = uStack_18;
      puStack_10 = (undefined1 *)0x838c48;
      puStack_14 = (undefined1 *)0x838c40;
      FUN_00819788(DAT_008c5b8c);
      return;
    }
    puStack_10 = (undefined1 *)0x838c56;
    FUN_00825d68(param_1,param_1[0x17]);
    puStack_10 = (undefined1 *)0x838c5e;
    FUN_00838cb0((int)param_1);
  }
  return;
}

