// 00819ffc FUN_00819ffc size=94

void FUN_00819ffc(int *param_1)

{
  undefined1 *puVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  if (*(int *)(param_1[2] + 8) < 1) {
    return;
  }
  puStack_10 = (undefined1 *)0x81a018;
  (**(code **)(*param_1 + 0x20))();
  puStack_14 = &LAB_0081a056;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  while (puVar1 = puStack_10, 0 < (int)((undefined4 *)param_1[2])[2]) {
    piVar2 = (int *)FUN_0081941c((undefined4 *)param_1[2]);
    FUN_00803b84(piVar2);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = (undefined1 *)0x81a05d;
  puStack_14 = (undefined1 *)0x81a055;
  (**(code **)(*param_1 + 0x24))(param_1,*param_1,puVar1);
  return;
}

