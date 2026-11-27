// 0081d6a4 FUN_0081d6a4 size=128

void FUN_0081d6a4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_18 = &LAB_0081d71f;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar1 = FUN_0081f064(*(int *)(param_4 + -8),*(int *)(param_4 + -0x18),param_3);
  uVar2 = (**(code **)(**(int **)(param_4 + -8) + 0x14))
                    (*(int **)(param_4 + -8),*(undefined4 *)(param_4 + -0x1c),iVar1);
  *(undefined4 *)(param_4 + -0x14) = uVar2;
  iVar1 = FUN_00803d80(*(int **)(param_4 + -0x14),param_4,extraout_ECX);
  *(int *)(*(int *)(param_4 + -8) + 0x2c) = iVar1;
  if (iVar1 == 0) {
    *(undefined4 *)(*(int *)(param_4 + -8) + 0x2c) = *(undefined4 *)(*(int *)(param_4 + -8) + 0x18);
  }
  *in_FS_OFFSET = uStack_1c;
  return;
}

