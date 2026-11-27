// 0081d604 FUN_0081d604 size=125

void FUN_0081d604(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  ushort *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_18 = &LAB_0081d67c;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00803d80(*(int **)(param_4 + -0x14),*(undefined4 *)(*(int *)(param_4 + -8) + 0x2c),param_3);
  (**(code **)(**(int **)(param_4 + -8) + 0x1c))
            (*(int **)(param_4 + -8),*(undefined4 *)(param_4 + -0x14),param_4 + -0x1c);
  if ((*(byte *)(*(int *)(param_4 + -0x14) + 0x1c) & 0x10) != 0) {
    iVar2 = FUN_00818ca4(*(undefined4 *)(param_4 + -0x1c));
    if (iVar2 == *(int *)(param_4 + -0x14)) {
      puVar1 = (ushort *)(*(int *)(param_4 + -0x14) + 0x1c);
      *puVar1 = *puVar1 | 0x200;
    }
  }
  *in_FS_OFFSET = uStack_1c;
  return;
}

