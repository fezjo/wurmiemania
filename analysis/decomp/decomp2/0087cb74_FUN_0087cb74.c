// 0087cb74 FUN_0087cb74 size=133

void FUN_0087cb74(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  undefined1 *puVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x40);
  if (piVar1[2] == 0) {
    uStack_c = 0x87cb91;
    FUN_0086e3d4(piVar1);
    if (*(int *)(*(int *)(*(int *)(param_4 + -4) + 0x40) + 8) == 0) {
      uStack_c = 0x87cbb4;
      FUN_00804914("Assertion failure");
    }
  }
  uStack_c = 0x1300;
  uStack_10 = *(undefined4 *)(*(int *)(*(int *)(param_4 + -4) + 0x40) + 8);
  puStack_14 = (undefined1 *)0x87cbcb;
  glNewList();
  puStack_18 = &LAB_0087cbf9;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(param_4 + -4) + 100))(*(int **)(param_4 + -4),param_1);
  puVar2 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0087cc00;
  puStack_18 = (undefined1 *)0x87cbf8;
  glEndList(0,uStack_1c,puVar2);
  return;
}

